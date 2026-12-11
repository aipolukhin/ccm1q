/* Inverse of backend_materialize_expression (0042101d), from its code, parsed once in the
   code's order over the nodes' words (a journal: the tree before, the constructors' results
   as made, crunch's tree at entry and after): under a mode a register node (10) of a taken
   register (its mask in the registers taken at entry) or of none, and without a mode any
   node, is spilled: its type copied (copy_words8), a frame slot of it allocated
   (allocate_frame_slot, no name: the frame size before and after its delta), its frame
   address (frame_off) indirected (make_indirection: flags +8 bit 1 set, word +0x28 zero); a
   register node of no register becomes the indirection (copy_words48) with a closed spill
   (new_closed_spill of the slot and the delta); another one gets an open spill record (new_open_spill,
   in the indirection's word +0x28) and becomes an assignment (make_node 51 of the
   indirection and its copy, backend_copy_expression_node, of its type; copy_words48) crunched
   (crunch, flags 80) in section 0 (select_section) between begin_drop_region and
   end_drop_region, the record set to those positions, the slot and the delta
   (spill_record_set).  Under a mode a register node of a free register has its register
   released (ccm_release_register) and none (-1).  So the journal, the registers taken and
   the trace give the node's words after (the closed spill's, the released one's) and the
   records' arguments (inv_backend_materialize_expression_member: 1, 0, or -1 for a node the
   journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char backend_opcode_class_flags_materialize[98] __asm__("DAT_004bd5a0");
extern unsigned int register_masks_materialize[24] __asm__("DAT_004bc490");

typedef struct { unsigned int pointer; InvNode node; } MaterializeNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  MaterializeNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
} MaterializeState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const MaterializeNode *)a)->pointer, y = ((const MaterializeNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int node_set(MaterializeState *s, unsigned int pointer, const InvNode *node)
{
  MaterializeNode **found;
  if ( s->pool_count >= s->pool_max )
    return 0;
  s->pool[s->pool_count].pointer = pointer;
  if ( !(found = tsearch(&s->pool[s->pool_count], &s->root, compare_pointer)) )
    return 0;
  if ( *found == &s->pool[s->pool_count] )
    ++s->pool_count;
  (*found)->node = *node;
  return 1;
}

static InvNode *node_of(MaterializeState *s, unsigned int pointer)
{
  MaterializeNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, compare_pointer)) ? &(*found)->node : 0;
}

/* the journal's words up to the trace position (its entries in record order) */
static int applied(MaterializeState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( !node_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

/* the next record of the kind (of the first argument unless any); the journal applied after it */
static const InvDriverCall *take(MaterializeState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

/* crunch's tree at entry (the journal's next entries, in its walk's order: a leaf alone, a
   unary node's operand, a binary node's two, others' three) the nodes' words as made */
static int entry_tree(MaterializeState *s, unsigned int pointer)
{
  const InvNode *n;
  int flags;
  if ( !pointer )
    return 1;
  if ( !(n = node_of(s, pointer)) )
    return -1;
  if ( s->applied >= s->journal_count || s->journal[s->applied].record != s->k || s->journal[s->applied].pointer != pointer
       || memcmp(&s->journal[s->applied].node, n, sizeof(*n)) )
    return 0;
  ++s->applied, flags = backend_opcode_class_flags_materialize[(signed char)n->opcode_0a];
  if ( flags & 0x10 )
    return 1;
  {
    unsigned int left = n->left_1c, right = n->right_20, third = n->third_24;
    int status;
    if ( (status = entry_tree(s, left)) != 1 || (flags & 0x20) )
      return status;
    if ( (status = entry_tree(s, right)) != 1 || (flags & 0x40) )
      return status;
    return entry_tree(s, third);
  }
}

static int materialized(MaterializeState *s, unsigned int node, int mode, unsigned int registers_taken)
{
  const InvDriverCall *c;
  InvNode *n = node_of(s, node), *m;
  unsigned int type, offset, frame_address, indirection;
  int status, delta;
  if ( !n )
    return -1;
  if ( mode && (signed char)n->opcode_0a == 10 && n->left_1c != 0xffffffffu )
  {
    if ( n->left_1c >= 24 )
      return -1;
    if ( !(register_masks_materialize[n->left_1c] & registers_taken) )
    {
      if ( !(c = take(s, INV_DRIVER_RELEASE_REGISTER, n->left_1c, 0, &status)) )
        return status;
      if ( c->value != ~register_masks_materialize[c->a] )
        return 0;
      n = node_of(s, node), n->left_1c = 0xffffffffu;
      return memcmp((const void *)node, n, sizeof(*n)) == 0;
    }
  }
  if ( !(c = take(s, INV_DRIVER_COPY8, 0, 1, &status)) )
    return status;
  if ( c->b != node || c->c != ((const unsigned int *)n)[0] || c->d != ((const unsigned int *)n)[1] )
    return 0;
  type = c->a;
  if ( !(c = take(s, INV_DRIVER_FRAME_SLOT, type, 0, &status)) )
    return status;
  if ( c->b )
    return 0;
  offset = c->value, delta = (int)c->d - (int)c->out;
  if ( !(c = take(s, INV_DRIVER_FRAME_OFF, offset, 0, &status)) )
    return status;
  if ( c->b != type )
    return 0;
  frame_address = c->value;
  if ( !(c = take(s, INV_DRIVER_MAKE_INDIRECTION, frame_address, 0, &status)) )
    return status;
  indirection = c->value;
  if ( !(m = node_of(s, indirection)) )
    return -1;
  m->flags_08 |= 1, m->unknown_28 = 0;
  n = node_of(s, node);
  if ( (signed char)n->opcode_0a == 10 && n->left_1c == 0xffffffffu )
  {
    if ( !(c = take(s, INV_DRIVER_COPY48, node, 0, &status)) )
      return status;
    if ( c->b != indirection )
      return 0;
    *node_of(s, node) = *node_of(s, indirection);
    if ( !(c = take(s, INV_DRIVER_CLOSED_SPILL, offset, 0, &status)) )
      return status;
    if ( (int)c->b != delta )
      return 0;
    return memcmp((const void *)node, node_of(s, node), sizeof(InvNode)) == 0;
  }
  {
    unsigned int record, copy, assignment, before_position, after_position;
    InvNode *from;
    if ( !(c = take(s, INV_DRIVER_OPEN_SPILL, 0, 0, &status)) )
      return status;
    record = c->value, node_of(s, indirection)->unknown_28 = record;
    if ( !(c = take(s, INV_DRIVER_COPY_NODE, node, 0, &status)) )
      return status;
    copy = c->value, n = node_of(s, node);
    if ( !(from = node_of(s, copy)) )
      return -1;
    if ( memcmp(n, from, 0x18) || memcmp((const char *)n + 0x1c, (const char *)from + 0x1c, sizeof(*n) - 0x1c) )
      return 0;
    if ( !(c = take(s, INV_DRIVER_MAKE_NODE, 51, 0, &status)) )
      return status;
    if ( c->b != indirection || c->c != copy || c->d != type )
      return 0;
    assignment = c->value;
    if ( !(c = take(s, INV_DRIVER_COPY48, node, 0, &status)) )
      return status;
    if ( c->b != assignment || !node_of(s, assignment) )
      return c->b != assignment ? 0 : -1;
    *node_of(s, node) = *node_of(s, assignment);
    if ( !(c = take(s, INV_DRIVER_SELECT_SECTION, 0, 0, &status)) || !(c = take(s, INV_DRIVER_BEGIN_DROP, 0, 0, &status)) )
      return status;
    before_position = c->value;
    if ( !(c = take(s, INV_DRIVER_CRUNCH, node, 0, &status)) )
      return status;
    if ( c->b || c->c != 80 || c->d || c->e || c->out )
      return 0;
    n = node_of(s, node);
    {
      unsigned int at_opcode = (unsigned int)(int)(signed char)n->opcode_0a, at_left = n->left_1c, at_right = n->right_20;   /* (its words at entry) */
      int got;
      if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_CRUNCH_STATE || s->calls[s->k].a != at_opcode )
        return 0;
      c = &s->calls[s->k++];   /* (its tree at entry checked before the journal goes on) */
      if ( c->b != at_left || c->c != at_right || c->out || c->value )
        return 0;
      if ( (got = entry_tree(s, node)) != 1 || !applied(s) )
        return got == 1 ? -1 : got;
    }
    if ( !(c = take(s, INV_DRIVER_END_DROP, 0, 0, &status)) )
      return status;
    after_position = c->value;
    if ( !(c = take(s, INV_DRIVER_SPILL_SET, record, 0, &status)) )
      return status;
    return c->b == before_position && c->c == after_position && c->d == offset && (int)c->e == delta;
  }
}

int inv_backend_materialize_expression_member(const void *node, int mode, unsigned int registers_taken, const InvNodeAt *journal, int journal_count,
                                              const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  MaterializeState s;
  int status;
  s.journal = journal, s.journal_count = journal_count, s.applied = 0, s.root = 0, s.pool = work, s.pool_count = 0;
  s.pool_max = (int)(work_size / sizeof(MaterializeNode)), s.calls = calls, s.count = count, s.k = 0;
  status = !applied(&s) ? -1 : materialized(&s, (unsigned int)node, mode, registers_taken);
  if ( status == 1 )
    status = s.k == count;
  tdestroy(s.root, kept);
  return status;
}
