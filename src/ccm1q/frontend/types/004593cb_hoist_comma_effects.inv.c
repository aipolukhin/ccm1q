/* Inverse of hoist_comma_effects (004593cb), from its code and its own recursion (a direct
   call: its records inline), parsed once in the code's order over the tree before the call
   (the wrapper's snapshot, sorted for bsearch) and the code's own field writes: a COMMA (49)
   under a parent that keeps it (class 2, 50, 33) stays; another has its head added to the
   block of the slot (bb_aen_blk, effects not split), its tail retyped to the COMMA's type when
   that is not void (copy_words8, header_is_void) and hoisted in its place; a 50's right then
   left operand hoisted in place; a cast (33) without flag 0x40 of a COMMA has its head added,
   its tail retyped and made the cast's operand, the cast hoisted again; a leaf stays; a unary
   node's operand, a binary one's both, hoisted in place.  The slot's block is the current
   block (current_block: bb_aen_blk records the block after) or the caller's.  So the tree
   before, the slot and the trace give the value and the tree's operands after
   (inv_hoist_comma_effects_member: 1, 0, or -1 for a node the snapshot does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char backend_opcode_class_flags_hoist[98] __asm__("DAT_004bd5a0");
extern unsigned int current_block_hoist __asm__("DAT_004bd66c");

typedef struct { unsigned int pointer; InvNode node; } HoistNode;
typedef struct
{
  const InvNodeBefore *before;
  int before_count;
  void *root;
  HoistNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  int slot_current;   /* (the slot is current_block's) */
  unsigned int slot_block, current;
} HoistState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const HoistNode *)a)->pointer, y = ((const HoistNode *)b)->pointer;
  return (x > y) - (x < y);
}

static int compare_before(const void *key, const void *entry)
{
  unsigned int a = *(const unsigned int *)key, b = ((const InvNodeBefore *)entry)->pointer;
  return (a > b) - (a < b);
}

static void kept(void *node)
{
  (void)node;
}

/* a node's words now: written by the call, else before it */
static InvNode *node_of(HoistState *s, unsigned int pointer)
{
  HoistNode key, **found;
  const InvNodeBefore *b;
  key.pointer = pointer;
  if ( (found = tfind(&key, &s->root, compare_pointer)) )
    return &(*found)->node;
  if ( s->pool_count >= s->pool_max || !(b = bsearch(&pointer, s->before, (unsigned int)s->before_count, sizeof(*s->before), compare_before)) )
    return 0;
  s->pool[s->pool_count].pointer = pointer, s->pool[s->pool_count].node = b->node;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_pointer)) )
    return 0;
  ++s->pool_count;
  return &(*found)->node;
}

static const InvDriverCall *take(HoistState *s, int kind, unsigned int a, int any)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return 0;
  return &s->calls[s->k++];
}

/* a COMMA's head added to the slot's block, its tail retyped: 1 with the tail */
static int head_added(HoistState *s, unsigned int comma, unsigned int *tail)
{
  const InvDriverCall *c, *type;
  InvNode *n = node_of(s, comma);
  if ( !n )
    return -1;
  if ( !(c = take(s, INV_DRIVER_BB_AEN_BLK, s->slot_current ? s->current : s->slot_block, 0)) || c->b != n->left_1c || c->c != 0 )
    return 0;
  s->current = c->out;
  if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != comma )
    return 0;
  *tail = n->right_20;
  if ( !(c = take(s, INV_DRIVER_IS_VOID, type->a, 0)) )
    return 0;
  if ( !c->value )
  {
    InvNode *t;
    if ( !(c = take(s, INV_DRIVER_COPY8, *tail, 0)) || c->b != type->a || c->c != type->c || c->d != type->d )
      return 0;
    if ( !(t = node_of(s, *tail)) )
      return -1;
    memcpy(&t->type, &type->c, 4), memcpy((unsigned char *)&t->type + 4, &type->d, 4);
  }
  return 1;
}

static int hoisted(HoistState *s, unsigned int tree, int parent_opcode, unsigned int *value)
{
  InvNode *n = node_of(s, tree);
  unsigned int operand;
  int opcode, flags, got;
  if ( !n )
    return -1;
  opcode = (signed char)n->opcode_0a;
  if ( opcode == 49 )
  {
    unsigned int tail;
    if ( (backend_opcode_class_flags_hoist[parent_opcode] & 2) || parent_opcode == 50 || parent_opcode == 33 )
      return *value = tree, 1;
    if ( (got = head_added(s, tree, &tail)) != 1 )
      return got;
    return hoisted(s, tail, 49, value);
  }
  if ( opcode == 50 )
  {
    if ( (got = hoisted(s, n->right_20, 50, &operand)) != 1 )
      return got;
    node_of(s, tree)->right_20 = operand;
    if ( (got = hoisted(s, node_of(s, tree)->left_1c, 50, &operand)) != 1 )
      return got;
    node_of(s, tree)->left_1c = operand;
    return *value = tree, 1;
  }
  if ( opcode == 33 && !(n->flags_08 & 0x40) )
  {
    InvNode *cast_operand = node_of(s, n->left_1c);
    unsigned int tail;
    if ( !cast_operand )
      return -1;
    if ( cast_operand->opcode_0a == 49 )
    {
      if ( (got = head_added(s, n->left_1c, &tail)) != 1 )
        return got;
      node_of(s, tree)->left_1c = tail;
      return hoisted(s, tree, parent_opcode, value);
    }
  }
  flags = backend_opcode_class_flags_hoist[opcode];
  if ( flags & 0x10 )
    return *value = tree, 1;
  if ( flags & 0x20 )
  {
    if ( (got = hoisted(s, n->left_1c, opcode, &operand)) != 1 )
      return got;
    node_of(s, tree)->left_1c = operand;
    return *value = tree, 1;
  }
  if ( flags & 0x40 )
  {
    if ( (got = hoisted(s, n->left_1c, opcode, &operand)) != 1 )
      return got;
    node_of(s, tree)->left_1c = operand;
    if ( (got = hoisted(s, node_of(s, tree)->right_20, opcode, &operand)) != 1 )
      return got;
    node_of(s, tree)->right_20 = operand;
  }
  return *value = tree, 1;
}

/* the operands written agree with the nodes now */
static int written_agree(HoistState *s)
{
  int j;
  for ( j = 0; j < s->pool_count; ++j )
  {
    const InvNode *now = (const InvNode *)s->pool[j].pointer;
    if ( now->left_1c != s->pool[j].node.left_1c || now->right_20 != s->pool[j].node.right_20 )
      return 0;
  }
  return 1;
}

int inv_hoist_comma_effects_member(const unsigned int *slot, unsigned int slot_block, const void *tree, int parent_opcode, unsigned int value,
                                   const InvNodeBefore *before, int before_count, unsigned int current_before, unsigned int current_after,
                                   const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  HoistState s;
  unsigned int got = 0;
  int result;
  s.before = before, s.before_count = before_count, s.root = 0, s.pool = work, s.pool_count = 0, s.pool_max = (int)(work_size / sizeof(HoistNode));
  s.calls = calls, s.count = count, s.k = 0, s.slot_current = slot == &current_block_hoist, s.slot_block = slot_block, s.current = current_before;
  result = hoisted(&s, (unsigned int)tree, parent_opcode, &got);
  if ( result == 1 )
    result = s.k == count && got == value && s.current == current_after && written_agree(&s);
  tdestroy(s.root, kept);
  return result;
}
