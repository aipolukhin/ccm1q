/* Inverse of bb_eret (00409125), from its code and its own recursion (a direct call: its
   records inline), parsed once in the code's order over the return value's spine before the
   call (the wrapper's snapshot, sorted for bsearch) and the code's own writes: a COMMA (49,
   50) has its head appended to the current block (append_expression), its pending effects
   (+0x10) moved after its tail's (ccm1q_construct_49_50 49) and its tail returned; a
   conditional (96, 97; pending effects an internal error) its test branched on (bb_ebcc), its
   else value returned in a new block (bb_beg), the test's jump to a new block, its then value
   returned; another value has its effects split off (remove_sides, then eval_en when it
   changed) and hoisted (hoist_comma_effects into the current block), the effects following
   a temporary holding it (make_temporary of its type, copy_expression_tree, make_assignment
   51, add_statement_expression); the block (none too: no value) ends in a return (+0x24 4)
   of the value (+0x30) and is closed (+4 bit 8), the value the block.  The current block
   after each callee is its record's.  So the spine before and the trace give the value and
   the blocks' ends (inv_bb_eret_member: 1, 0, or -1 for the internal errors and a node the
   snapshot does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int current_block_eret __asm__("DAT_004bd66c");

typedef struct { unsigned int pointer; InvNode node; } EretNode;
typedef struct { unsigned int block, value; } EretEnd;
typedef struct
{
  const InvNodeBefore *before;
  int before_count;
  void *root;
  EretNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int current;
  EretEnd ends[256];
  int end_count;
} EretState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const EretNode *)a)->pointer, y = ((const EretNode *)b)->pointer;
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

static InvNode *node_of(EretState *s, unsigned int pointer)
{
  EretNode key, **found;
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

static const InvDriverCall *take(EretState *s, int kind, unsigned int a, int any)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return 0;
  return &s->calls[s->k++];
}

static int added(EretState *s, int kind, unsigned int tree)
{
  const InvDriverCall *c = kind == INV_DRIVER_ADD_STMT ? take(s, kind, tree, 0) : take(s, kind, s->current, 0);
  if ( !c || (kind != INV_DRIVER_ADD_STMT && c->b != tree) )
    return 0;
  s->current = c->out;
  return 1;
}

static int ended(EretState *s, unsigned int value, unsigned int *block)
{
  if ( s->end_count >= 256 )
    return 0;
  s->ends[s->end_count].block = s->current, s->ends[s->end_count++].value = value;
  *block = s->current;
  return 1;
}

static int returned(EretState *s, unsigned int value, unsigned int *block)
{
  const InvDriverCall *c;
  InvNode *n;
  int opcode, got;
  if ( !value )
    return ended(s, 0, block) ? 1 : 0;
  if ( !(n = node_of(s, value)) )
    return -1;
  opcode = (signed char)n->opcode_0a;
  if ( opcode == 50 || opcode == 49 )
  {
    unsigned int pending = n->unknown_10, tail = n->right_20;
    InvNode *t;
    if ( !added(s, INV_DRIVER_APPEND_EXPRESSION, n->left_1c) )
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
    return returned(s, tail, block);
  }
  if ( opcode != 96 && opcode != 97 )
  {
    unsigned int effects;
    if ( !(c = take(s, INV_DRIVER_REMOVE_SIDES, value, 0)) || c->c != 4 || c->d )
      return 0;
    effects = c->out;
    if ( c->value && !take(s, INV_DRIVER_EVAL_EN, value, 0) )
      return 0;
    if ( !(c = take(s, INV_DRIVER_HOIST, (unsigned int)&current_block_eret, 0)) || c->b != value || c->c != 4 )
      return 0;
    value = c->value, s->current = c->out;
    if ( effects )
    {
      unsigned int temporary, copy;
      if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, value, 0)) )
        return 0;
      temporary = c->value;
      if ( !(c = take(s, INV_DRIVER_COPY_TREE, temporary, 0)) )
        return 0;
      copy = c->value;
      if ( !(c = take(s, INV_DRIVER_MAKE_ASSIGNMENT, 51, 0)) || c->b != copy || c->c != value )
        return 0;
      if ( !added(s, INV_DRIVER_ADD_STMT, c->value) || !added(s, INV_DRIVER_ADD_STMT, effects) )
        return 0;
      value = temporary;
    }
    return ended(s, value, block) ? 1 : 0;
  }
  {
    unsigned int false_jump, else_block;
    if ( n->unknown_10 )
      return -1;   /* (bb_eret: unexpected side) */
    if ( !(c = take(s, INV_DRIVER_BB_EBCC, n->left_1c, 0)) )
      return 0;
    false_jump = c->value, s->current = c->out;
    if ( !(c = take(s, INV_DRIVER_BB_BEG, s->current, 0)) )
      return 0;
    s->current = c->value;
    if ( (got = returned(s, node_of(s, value)->third_24, &else_block)) != 1 )
      return got;
    if ( !(c = take(s, INV_DRIVER_BB_BEG, s->current, 0)) )
      return 0;
    s->current = c->value;
    if ( !(c = take(s, INV_DRIVER_JUMP_TARGET, false_jump, 0)) || c->b != s->current )
      return 0;
    return returned(s, node_of(s, value)->right_20, block);
  }
}

int inv_bb_eret_member(const void *value, unsigned int result, const InvNodeBefore *before, int before_count, unsigned int current_before,
                       unsigned int current_after, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  static EretState s;
  unsigned int got = 0;
  int status, j;
  s.before = before, s.before_count = before_count, s.root = 0, s.pool = work, s.pool_count = 0, s.pool_max = (int)(work_size / sizeof(EretNode));
  s.calls = calls, s.count = count, s.k = 0, s.current = current_before, s.end_count = 0;
  status = returned(&s, (unsigned int)value, &got);
  if ( status == 1 )
  {
    status = s.k == count && got == result && s.current == current_after;
    for ( j = 0; status && j < s.end_count; ++j )   /* (the blocks' ends: a return of the value, closed) */
    {
      const unsigned char *block = (const unsigned char *)s.ends[j].block;
      status = block[36] == 4 && *(const unsigned int *)(block + 48) == s.ends[j].value && (block[4] & 8);
    }
  }
  tdestroy(s.root, kept);
  return status;
}
