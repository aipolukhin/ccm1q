/* Inverse of bb_esw (00409379), from its code and its own recursion (a direct call: its
   records inline), parsed once in the code's order over the selector's spine before the call
   (the wrapper's snapshot, sorted for bsearch), the fresh trees' words (a journal: each
   copy_expression_tree's and make_temporary's result as it was made) and the code's own
   writes: an assignment-like selector (class 0x84) to a simple address (is_simple_address)
   appended (append_expression) and its address copied in its place; a COMMA (49, 50) has its
   head appended, its pending effects (+0x10) moved after its tail's (ccm1q_construct_49_50 49)
   and its tail switched on; a conditional (96, 97) one the switch of a conditional
   (bb_esw_conditional; pending effects an internal error, -1); another selector has its
   effects split off (remove_sides, then eval_en when it changed) and hoisted
   (hoist_comma_effects into the current block; a conditional again the conditional's switch
   with the effects), the effects after a temporary
   holding it (make_temporary of its type, copy_expression_tree, make_assignment 51, a COMMA,
   append_expression), an assignment-like one to a simple address appended and its address
   copied; the block ends in a switch (+0x24 5) on the selector (+0x30) with the switch
   record (+0x34) and is closed (+4 bit 8), the value the block.  The current block after
   each callee is its record's.  So the spine before, the journal and the trace give the value
   and the block's end (inv_bb_esw_member: 1, 0, or -1 for the internal error and a node
   no snapshot gives). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int current_block_esw __asm__("DAT_004bd66c");
extern unsigned char backend_opcode_class_flags_esw[98] __asm__("DAT_004bd5a0");

typedef struct { unsigned int pointer; InvNode node; } EswNode;
typedef struct
{
  const InvNodeBefore *before;
  int before_count;
  const InvNodeAt *fresh;
  int fresh_count;
  void *root;
  EswNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int current;
} EswState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const EswNode *)a)->pointer, y = ((const EswNode *)b)->pointer;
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

static int node_set(EswState *s, unsigned int pointer, const InvNode *node, InvNode **out)
{
  EswNode **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_pointer)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->node = *node, *out = &(*found)->node;
  return 1;
}

static InvNode *node_of(EswState *s, unsigned int pointer)
{
  EswNode key, **found;
  const InvNodeBefore *b;
  InvNode *n;
  key.pointer = pointer;
  if ( (found = tfind(&key, &s->root, compare_pointer)) )
    return &(*found)->node;
  if ( !(b = bsearch(&pointer, s->before, (unsigned int)s->before_count, sizeof(*s->before), compare_before)) || !node_set(s, pointer, &b->node, &n) )
    return 0;
  return n;
}

static const InvDriverCall *take(EswState *s, int kind, unsigned int a, int any)
{
  const InvDriverCall *c;
  int j;
  InvNode *n;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return 0;
  c = &s->calls[s->k++];
  for ( j = 0; j < s->fresh_count; ++j )   /* (a fresh tree made by this record: its words as made) */
    if ( s->fresh[j].record == s->k && !node_set(s, s->fresh[j].pointer, &s->fresh[j].node, &n) )
      return 0;
  return c;
}

static int appended(EswState *s, unsigned int tree)
{
  const InvDriverCall *c = take(s, INV_DRIVER_APPEND_EXPRESSION, s->current, 0);
  if ( !c || c->b != tree )
    return 0;
  s->current = c->out;
  return 1;
}

/* an assignment-like selector to a simple address: appended, its address copied in its place */
static int address_copied(EswState *s, unsigned int *selector, int *copied)
{
  const InvDriverCall *c;
  InvNode *n = node_of(s, *selector);
  unsigned int address;
  *copied = 0;
  if ( !n )
    return -1;
  if ( !(backend_opcode_class_flags_esw[(signed char)n->opcode_0a] & 0x84) )
    return 1;
  address = n->left_1c;
  if ( !(c = take(s, INV_DRIVER_SIMPLE_ADDRESS, address, 0)) )
    return 0;
  if ( !c->value )
    return 1;
  if ( !(c = take(s, INV_DRIVER_COPY_TREE, address, 0)) )
    return 0;
  address = c->value;
  if ( !appended(s, *selector) )
    return 0;
  *selector = address, *copied = 1;
  return 1;
}

/* the switch of a conditional (bb_esw_conditional): a temporary of its type, the condition
   branched on (bb_ebcc), a new block, the temporary assigned the third operand (a copy:
   copy_expression_tree, make_assignment 51, add_statement_expression), the join jump recorded,
   a new block the condition's target, the temporary assigned the second operand, a new block
   the join's target, the split effects added; then the switch on the temporary (bb_esw: its own
   driver, its records in its trace), its block ending in the switch */
static int conditional_switched(EswState *s, unsigned int record, unsigned int selector, unsigned int effects, unsigned int *block)
{
  const InvDriverCall *c, *type;
  InvNode *n = node_of(s, selector);
  unsigned int temporary, jump, join, current, copy, assignment, operand, condition, operands[2];
  int side;
  if ( !n || !inv_bb_esw_conditional_operands(n, &condition, &operands[0], &operands[1]) )
    return -1;
  if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != selector || !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, type->a, 0)) )
    return 0;
  temporary = c->value;
  if ( !(c = take(s, INV_DRIVER_BB_EBCC, condition, 0)) )
    return 0;
  jump = c->value, current = c->out, join = 0;
  for ( side = 0; side < 2; ++side )   /* (the third operand, then the second) */
  {
    operand = operands[side];
    if ( !(c = take(s, INV_DRIVER_BB_BEG, current, 0)) )
      return 0;
    current = c->value;
    if ( side && (!(c = take(s, INV_DRIVER_JUMP_TARGET, jump, 0)) || c->b != current) )
      return 0;
    if ( !(c = take(s, INV_DRIVER_COPY_TREE, temporary, 0)) )
      return 0;
    copy = c->value;
    if ( !(c = take(s, INV_DRIVER_MAKE_ASSIGNMENT, 51, 0)) || c->b != copy || c->c != operand )
      return 0;
    assignment = c->value;
    if ( !(c = take(s, INV_DRIVER_ADD_STMT, assignment, 0)) || c->out != current )
      return 0;
    if ( !side )
    {
      if ( !(c = take(s, INV_DRIVER_RECORD_EXISTING, current, 0)) )
        return 0;
      join = c->value;
    }
  }
  if ( !(c = take(s, INV_DRIVER_BB_BEG, current, 0)) )
    return 0;
  current = c->value;
  if ( !(c = take(s, INV_DRIVER_JUMP_TARGET, join, 0)) || c->b != current || !(c = take(s, INV_DRIVER_ADD_STMT, effects, 0)) || c->out != current )
    return 0;
  s->current = current;
  {
    const unsigned char *b = (const unsigned char *)s->current;
    if ( b[36] != 5 || *(const unsigned int *)(b + 52) != record || !(b[4] & 8) )
      return 0;
  }
  return *block = s->current, 1;
}

static int switched(EswState *s, unsigned int record, unsigned int selector, unsigned int *block)
{
  const InvDriverCall *c;
  unsigned int effects = 0;
  int got, copied;
  InvNode *n;
  if ( selector )
  {
    int opcode;
    if ( (got = address_copied(s, &selector, &copied)) != 1 )
      return got;
    if ( !(n = node_of(s, selector)) )
      return -1;
    opcode = (signed char)n->opcode_0a;
    if ( opcode == 50 || opcode == 49 )
    {
      unsigned int pending = n->unknown_10, tail = n->right_20;
      InvNode *t;
      if ( !appended(s, n->left_1c) )
        return 0;
      if ( pending )
      {
        if ( !(t = node_of(s, tail)) )
          return -1;
        if ( t->unknown_10 )
        {
          if ( !(c = take(s, INV_DRIVER_CONSTRUCT, 0x40d010, 0)) || c->b != 49 || c->c != t->unknown_10 || c->d != pending )
            return 0;
          pending = c->value;
        }
        t->unknown_10 = pending;
      }
      return switched(s, record, tail, block);
    }
    if ( opcode == 96 || opcode == 97 )
      return n->unknown_10 ? -1 : conditional_switched(s, record, selector, 0, block);   /* (pending effects: bb_esw unexpected side, a template error) */
    if ( !(c = take(s, INV_DRIVER_REMOVE_SIDES, selector, 0)) || c->c != 4 || c->d )
      return 0;
    effects = c->out;
    if ( c->value && !take(s, INV_DRIVER_EVAL_EN, selector, 0) )
      return 0;
    if ( !(c = take(s, INV_DRIVER_HOIST, (unsigned int)&current_block_esw, 0)) || c->b != selector || c->c != 4 )
      return 0;
    selector = c->value, s->current = c->out;
    if ( selector && ((signed char)c->e == 96 || (signed char)c->e == 97) )
      return conditional_switched(s, record, selector, effects, block);
    if ( selector && !(n = node_of(s, selector)) )
    {
      InvNode hoisted;   /* (the hoisted one's opcode and operand from its record) */
      memset(&hoisted, 0, sizeof(hoisted)), hoisted.opcode_0a = (unsigned char)c->e, hoisted.left_1c = c->d;
      if ( !node_set(s, selector, &hoisted, &n) )
        return -1;
    }
  }
  if ( effects )
  {
    const InvDriverCall *type;
    unsigned int temporary, copy, saved;
    if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != selector || !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, type->a, 0)) )
      return 0;
    temporary = c->value;
    if ( !(c = take(s, INV_DRIVER_COPY_TREE, temporary, 0)) )
      return 0;
    copy = c->value;
    if ( !(c = take(s, INV_DRIVER_MAKE_ASSIGNMENT, 51, 0)) || c->b != copy || c->c != selector )
      return 0;
    saved = c->value;
    if ( !(c = take(s, INV_DRIVER_CONSTRUCT, 0x40d010, 0)) || c->b != 49 || c->c != saved || c->d != effects || !appended(s, c->value) )
      return 0;
    selector = temporary;
  }
  if ( selector && (got = address_copied(s, &selector, &copied)) != 1 )
    return got;
  {
    const unsigned char *b = (const unsigned char *)s->current;
    if ( b[36] != 5 || *(const unsigned int *)(b + 48) != selector || *(const unsigned int *)(b + 52) != record || !(b[4] & 8) )
      return 0;
  }
  return *block = s->current, 1;
}

int inv_bb_esw_member(const void *record, const void *selector, unsigned int value, const InvNodeBefore *before, int before_count, const InvNodeAt *fresh,
                      int fresh_count, unsigned int current_before, unsigned int current_after, const InvDriverCall *calls, int count, void *work,
                      unsigned int work_size)
{
  EswState s;
  unsigned int got = 0;
  int status;
  s.before = before, s.before_count = before_count, s.fresh = fresh, s.fresh_count = fresh_count, s.root = 0, s.pool = work, s.pool_count = 0;
  s.pool_max = (int)(work_size / sizeof(EswNode)), s.calls = calls, s.count = count, s.k = 0, s.current = current_before;
  status = switched(&s, (unsigned int)record, (unsigned int)selector, &got);
  if ( status == 1 )
    status = s.k == count && got == value && s.current == current_after;
  tdestroy(s.root, kept);
  return status;
}
