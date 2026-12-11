/* Inverse of split_argument_sequence (0045a685), from its code and its own recursion (a direct
   call: its records inline), parsed once in the code's order over the argument list before
   the call (the wrapper's snapshot, sorted for bsearch) and the code's own writes: a list
   node (50) its left then right arguments; a push (33), out of a sequence between
   add_svstk_push and add_svstk_pop: of a conditional value the block split (bbl_split), the
   test negated (make_logical_not) branched on (bbl_ebcc), the then and else values pushed
   (make_unary_node 0x21 of the push's type) in new blocks (bbl_beg, bbl_aexp) joined by
   recorded jumps (ccm1q_record_existing, set_jump_target), the block the split's; of a COMMA
   its head split in sequence and the push's operand its tail, the push split again; else the
   operand's calls split (split_calls_in_tree into the block) and the push an expression
   action (bb_iexp_an); a COMMA its head, its tail retyped (copy_words8 when not void) and
   split; another argument with side effects (has_side_effects) its calls split and an
   expression action, between the svstk actions out of a sequence; the value the block.  So
   the list before and the trace give the value and the pushes' operands
   (inv_split_argument_sequence_member: 1, 0, or -1 for a node the snapshot does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct { unsigned int pointer; InvNode node; } SequenceNode;
typedef struct
{
  const InvNodeBefore *before;
  int before_count;
  void *root;
  SequenceNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int item;
  unsigned int written[256][2];   /* (a push and the operand written into it) */
  int written_count;
} SequenceState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const SequenceNode *)a)->pointer, y = ((const SequenceNode *)b)->pointer;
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

static InvNode *node_of(SequenceState *s, unsigned int pointer)
{
  SequenceNode key, **found;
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

static const InvDriverCall *take(SequenceState *s, int kind, unsigned int a)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind || s->calls[s->k].a != a )
    return 0;
  return &s->calls[s->k++];
}

/* a record of the block and the split item: its value */
static int blocked(SequenceState *s, int kind, unsigned int block, unsigned int *value)
{
  const InvDriverCall *c = take(s, kind, block);
  if ( !c || c->b != s->item )
    return 0;
  *value = c->value;
  return 1;
}

/* the calls in a tree split into the block, then the tree an expression action */
static int inserted(SequenceState *s, unsigned int *block, unsigned int tree, unsigned int expression)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_SPLIT_TREE )   /* (its slot a stack word of this call: the block in d) */
    return 0;
  c = &s->calls[s->k++];
  if ( c->d != *block || c->b != s->item || c->c != tree )
    return 0;
  *block = c->out;
  if ( !(c = take(s, INV_DRIVER_INSERT_EXPRESSION, *block)) || c->b != s->item || c->c != expression )
    return 0;
  return 1;
}

static int pushed(SequenceState *s, unsigned int block, unsigned int push, unsigned int *value);

static int split(SequenceState *s, unsigned int block, unsigned int argument, int in_sequence, unsigned int *value)
{
  const InvDriverCall *c;
  InvNode *n = node_of(s, argument);
  unsigned int ignored;
  int opcode, got;
  if ( !n )
    return -1;
  opcode = (signed char)n->opcode_0a;
  if ( opcode == 50 )
  {
    if ( (got = split(s, block, n->left_1c, in_sequence, &block)) != 1 )
      return got;
    return split(s, block, node_of(s, argument)->right_20, in_sequence, value);
  }
  if ( opcode == 33 )
  {
    if ( !in_sequence && !blocked(s, INV_DRIVER_SVSTK_PUSH, block, &ignored) )
      return 0;
    if ( (got = pushed(s, block, argument, &block)) != 1 )
      return got;
    if ( !in_sequence && !blocked(s, INV_DRIVER_SVSTK_POP, block, &ignored) )
      return 0;
    return *value = block, 1;
  }
  if ( opcode == 49 )
  {
    const InvDriverCall *type;
    unsigned int tail;
    if ( (got = split(s, block, n->left_1c, in_sequence, &block)) != 1 )
      return got;
    if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_COPY8 || s->calls[s->k].b != argument )
      return 0;
    type = &s->calls[s->k++], tail = node_of(s, argument)->right_20;
    if ( !(c = take(s, INV_DRIVER_IS_VOID, type->a)) )
      return 0;
    if ( !c->value && (!(c = take(s, INV_DRIVER_COPY8, tail)) || c->b != type->a) )
      return 0;
    return split(s, block, tail, in_sequence, value);
  }
  if ( !(c = take(s, INV_DRIVER_HAS_SIDE_EFFECTS, argument)) )
    return 0;
  if ( c->value )
  {
    if ( !in_sequence && !blocked(s, INV_DRIVER_SVSTK_PUSH, block, &ignored) )
      return 0;
    if ( !inserted(s, &block, argument, argument) )
      return 0;
    if ( !in_sequence && !blocked(s, INV_DRIVER_SVSTK_POP, block, &ignored) )
      return 0;
  }
  return *value = block, 1;
}

/* a push (33): of a conditional value, of a COMMA, of another operand */
static int pushed(SequenceState *s, unsigned int block, unsigned int push, unsigned int *value)
{
  const InvDriverCall *c, *type;
  InvNode *p = node_of(s, push), *operand;
  int got, child;
  if ( !p || !(operand = node_of(s, p->left_1c)) )
    return -1;
  child = (signed char)operand->opcode_0a;
  if ( child == 96 || child == 97 )
  {
    unsigned int conditional = p->left_1c, continuation, test_jump, false_block, then_block, else_block, then_end_jump, after_block, unary;
    InvNode *t = node_of(s, conditional);
    if ( !blocked(s, INV_DRIVER_BBL_SPLIT, block, &continuation) )
      return 0;
    if ( s->k >= s->count || s->calls[s->k].kind != INV_DRIVER_COPY8 || s->calls[s->k].b != push )
      return 0;
    type = &s->calls[s->k++];
    if ( !(c = take(s, INV_DRIVER_LOGICAL_NOT, t->left_1c)) || !(c = take(s, INV_DRIVER_BBL_EBCC, block)) || c->b != c[-1].value )
      return 0;
    test_jump = c->value, false_block = c->out;
    if ( !(c = take(s, INV_DRIVER_BBL_BEG, false_block)) )
      return 0;
    then_block = c->value;
    if ( !(c = take(s, INV_DRIVER_MAKE_UNARY, 0x21)) || c->b != t->right_20 || c->c != type->a )
      return 0;
    unary = c->value;
    if ( !(c = take(s, INV_DRIVER_BBL_AEXP, then_block)) || c->b != unary )
      return 0;
    then_block = c->value;
    if ( !(c = take(s, INV_DRIVER_RECORD_EXISTING, then_block)) )
      return 0;
    then_end_jump = c->value;
    if ( !(c = take(s, INV_DRIVER_BBL_BEG, then_end_jump)) )
      return 0;
    else_block = c->value;
    if ( !(c = take(s, INV_DRIVER_JUMP_TARGET, test_jump)) || c->b != else_block )
      return 0;
    if ( !(c = take(s, INV_DRIVER_MAKE_UNARY, 0x21)) || c->b != t->third_24 || c->c != type->a )
      return 0;
    unary = c->value;
    if ( !(c = take(s, INV_DRIVER_BBL_AEXP, else_block)) || c->b != unary )
      return 0;
    else_block = c->value;
    if ( !(c = take(s, INV_DRIVER_BBL_BEG, else_block)) )
      return 0;
    after_block = c->value;
    if ( !(c = take(s, INV_DRIVER_JUMP_TARGET, then_end_jump)) || c->b != after_block )
      return 0;
    return *value = continuation, 1;
  }
  if ( child == 49 )
  {
    unsigned int comma = p->left_1c;
    if ( (got = split(s, block, operand->left_1c, 1, &block)) != 1 )
      return got;
    node_of(s, push)->left_1c = node_of(s, comma)->right_20;
    if ( s->written_count >= 256 )
      return -1;
    s->written[s->written_count][0] = push, s->written[s->written_count++][1] = node_of(s, push)->left_1c;
    return pushed(s, block, push, value);
  }
  if ( !inserted(s, &block, p->left_1c, push) )
    return 0;
  return *value = block, 1;
}

/* the pushes' operands written agree with the nodes now (the last write of each) */
static int written_agree(SequenceState *s)
{
  int j;
  for ( j = 0; j < s->written_count; ++j )
    if ( ((const InvNode *)s->written[j][0])->left_1c != node_of(s, s->written[j][0])->left_1c )
      return 0;
  return 1;
}

int inv_split_argument_sequence_member(unsigned int block, const void *item, const void *argument, int in_sequence, unsigned int value,
                                       const InvNodeBefore *before, int before_count, const InvDriverCall *calls, int count, void *work,
                                       unsigned int work_size)
{
  SequenceState s;
  unsigned int got = 0;
  int result;
  s.before = before, s.before_count = before_count, s.root = 0, s.pool = work, s.pool_count = 0, s.pool_max = (int)(work_size / sizeof(SequenceNode));
  s.calls = calls, s.count = count, s.k = 0, s.item = (unsigned int)item, s.written_count = 0;
  result = split(&s, block, (unsigned int)argument, in_sequence, &got);
  if ( result == 1 )
    result = s.k == count && got == value && written_agree(&s);
  tdestroy(s.root, kept);
  return result;
}
