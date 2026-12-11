/* Inverse of split_conditional_values (00459c2d), from its code and its own recursion (a
   direct call: its records inline), parsed once in the code's order over the tree before the
   call (the wrapper's snapshot, sorted for bsearch), the fresh trees' words (a journal: each
   constructor's result as it was made, a temporary's variable too) and the code's own writes:
   a COMMA's head becomes a statement of the slot's block (changed: bbl_split, bbl_aexp), its
   tail retyped (copy_words8 when not void) split in its place; a leaf stays, a unary node
   (not a cast flagged 0x40) and a binary one split their operands in place; a conditional
   value outside a statement or cast (changed) is split into blocks (bbl_split; its test
   negated, make_logical_not, branched on, bbl_ebcc; bbl_beg) with its then and else values
   assigned to a temporary of the value's type (make_temporary, copy_expression_tree,
   make_assignment 51, bbl_aexp) or, for a memory result type (backend_type_class,
   backend_select_result_rule), to a pointer temporary (make_pointer_type) of the value's
   address (a read's operand retyped, a leaf's make_address_node, another value held in a
   temporary first: its variable marked +8 0x400 without 0x800, retyped, a COMMA), joined by
   recorded jumps (ccm1q_record_existing, set_jump_target); the value the temporary (its
   indirection, make_indirection, through a pointer), the slot the split's block.  So the tree
   before, the journal and the trace give the value, the slot's block and the operands written
   (inv_split_conditional_values_member: 1, 0, or -1 for a node no snapshot gives). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char backend_opcode_class_flags_split[98] __asm__("DAT_004bd5a0");

typedef struct { unsigned int pointer; InvNode node; } SplitNode;
typedef struct
{
  const InvNodeBefore *before;
  int before_count;
  const InvNodeAt *fresh;
  int fresh_count;
  void *root;
  SplitNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int item, slot, changed;
  unsigned int written[512][2];   /* (a node's operand field address and the value written) */
  int written_count;
  unsigned int marked[64];   /* (the symbols marked) */
  int marked_count;
} SplitState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const SplitNode *)a)->pointer, y = ((const SplitNode *)b)->pointer;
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

static int node_set(SplitState *s, unsigned int pointer, const InvNode *node)
{
  SplitNode **found;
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

static InvNode *node_of(SplitState *s, unsigned int pointer)
{
  SplitNode key, **found;
  const InvNodeBefore *b;
  key.pointer = pointer;
  if ( !(found = tfind(&key, &s->root, compare_pointer)) )
  {
    if ( !(b = bsearch(&pointer, s->before, (unsigned int)s->before_count, sizeof(*s->before), compare_before)) || !node_set(s, pointer, &b->node) )
      return 0;
    found = tfind(&key, &s->root, compare_pointer);
  }
  return &(*found)->node;
}

static const InvDriverCall *take(SplitState *s, int kind, unsigned int a, int any)
{
  const InvDriverCall *c;
  int j;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return 0;
  c = &s->calls[s->k++];
  for ( j = 0; j < s->fresh_count; ++j )   /* (a fresh tree made by this record: its words as made) */
    if ( s->fresh[j].record == s->k )
      node_set(s, s->fresh[j].pointer, &s->fresh[j].node);
  return c;
}

static int wrote(SplitState *s, unsigned int field, unsigned int value)
{
  if ( s->written_count >= 512 )
    return 0;
  s->written[s->written_count][0] = field, s->written[s->written_count++][1] = value;
  return 1;
}

/* bbl_split of the slot's block: the block after the split */
static int split_block(SplitState *s, unsigned int *block)
{
  const InvDriverCall *c = take(s, INV_DRIVER_BBL_SPLIT, s->slot, 0);
  if ( !c || c->b != s->item )
    return 0;
  *block = c->value;
  return 1;
}

static int aexp(SplitState *s, unsigned int block, unsigned int tree, unsigned int *value)
{
  const InvDriverCall *c = take(s, INV_DRIVER_BBL_AEXP, block, 0);
  if ( !c || c->b != tree )
    return 0;
  *value = c->value;
  return 1;
}

static int assigned(SplitState *s, unsigned int temporary, unsigned int right, unsigned int *value)
{
  const InvDriverCall *c = take(s, INV_DRIVER_COPY_TREE, temporary, 0);
  unsigned int copy;
  if ( !c )
    return 0;
  copy = c->value;
  if ( !(c = take(s, INV_DRIVER_MAKE_ASSIGNMENT, 51, 0)) || c->b != copy || c->c != right )
    return 0;
  *value = c->value;
  return 1;
}

/* a variable symbol marked (its address taken): 0x400 without 0x800 now */
static int mark(SplitState *s, unsigned int node)
{
  InvNode *n = node_of(s, node);
  if ( !n )
    return -1;
  if ( n->opcode_0a != 9 )
    return 1;
  if ( (*(const unsigned int *)(n->left_1c + 8) & 0xc00) != 0x400 )
    return 0;
  return 1;
}

/* the address of a value for a memory result: a read's operand retyped, a leaf's address, a
   value held in a temporary (its variable marked, retyped, a COMMA) */
static int address_of(SplitState *s, unsigned int value, unsigned int value_type, unsigned int pointer_type, unsigned int *address)
{
  const InvDriverCall *c;
  InvNode *n = node_of(s, value);
  int got;
  if ( !n )
    return -1;
  if ( n->opcode_0a == 19 )
  {
    *address = n->left_1c;
    if ( !(c = take(s, INV_DRIVER_COPY8, *address, 0)) || c->b != pointer_type )
      return 0;
  }
  else if ( backend_opcode_class_flags_split[(signed char)n->opcode_0a] & 0x10 )
  {
    if ( !(c = take(s, INV_DRIVER_MAKE_ADDRESS, value, 0)) )
      return 0;
    *address = c->value;
  }
  else
  {
    unsigned int temporary, variable, saved;
    InvNode *t;
    if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, value_type, 0)) )
      return 0;
    temporary = c->value;
    if ( !assigned(s, temporary, value, &saved) || !(t = node_of(s, temporary)) )
      return t ? 0 : -1;
    variable = t->left_1c;
    if ( (got = mark(s, variable)) != 1 )
      return got;
    if ( !(c = take(s, INV_DRIVER_COPY8, variable, 0)) || c->b != pointer_type )
      return 0;
    if ( !(c = take(s, INV_DRIVER_CONSTRUCT, 0x40d010, 0)) || c->b != 49 || c->c != saved || c->d != variable )
      return 0;
    *address = c->value;
  }
  return mark(s, *address);
}

static int splitted(SplitState *s, unsigned int tree, int parent_opcode, unsigned int *value)
{
  const InvDriverCall *c, *type;
  InvNode *n = node_of(s, tree);
  unsigned int operand;
  int opcode, flags, got;
  if ( !n )
    return -1;
  opcode = (signed char)n->opcode_0a;
  if ( opcode == 49 )
  {
    unsigned int tail_block, ignored, right;
    s->changed |= 1;
    if ( !split_block(s, &tail_block) || !aexp(s, s->slot, n->left_1c, &ignored) )
      return 0;
    s->slot = tail_block;
    if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != tree )
      return 0;
    right = node_of(s, tree)->right_20;
    if ( !(c = take(s, INV_DRIVER_IS_VOID, type->a, 0)) )
      return 0;
    if ( !c->value && (!(c = take(s, INV_DRIVER_COPY8, right, 0)) || c->b != type->a) )
      return 0;
    return splitted(s, right, 49, value);
  }
  if ( (opcode != 96 && opcode != 97) || parent_opcode == 4 || parent_opcode == 33 )
  {
    flags = backend_opcode_class_flags_split[opcode];
    if ( flags & 0x10 )
      return *value = tree, 1;
    if ( flags & 0x20 )
    {
      if ( opcode != 33 || !(n->flags_08 & 0x40) )
      {
        if ( (got = splitted(s, n->left_1c, opcode, &operand)) != 1 )
          return got;
        node_of(s, tree)->left_1c = operand;
        if ( !wrote(s, tree + 28, operand) )
          return -1;
      }
      return *value = tree, 1;
    }
    if ( flags & 0x40 )
    {
      if ( (got = splitted(s, n->left_1c, opcode, &operand)) != 1 )
        return got;
      node_of(s, tree)->left_1c = operand;
      if ( !wrote(s, tree + 28, operand) || (got = splitted(s, node_of(s, tree)->right_20, opcode, &operand)) != 1 )
        return got == 1 ? -1 : got;
      node_of(s, tree)->right_20 = operand;
      if ( !wrote(s, tree + 32, operand) )
        return -1;
    }
    return *value = tree, 1;
  }
  {
    unsigned int continuation, test_jump, false_block, then_block, then_end, else_block, after_block, result = 0, store, arm;
    unsigned int value_type = 0, pointer_type = 0;
    int via_pointer = 0, is_void;
    s->changed |= 1;
    if ( !split_block(s, &continuation) )
      return 0;
    if ( !(c = take(s, INV_DRIVER_LOGICAL_NOT, n->left_1c, 0)) || !(c = take(s, INV_DRIVER_BBL_EBCC, s->slot, 0)) || c->b != c[-1].value )
      return 0;
    test_jump = c->value, false_block = c->out;
    if ( !(c = take(s, INV_DRIVER_BBL_BEG, false_block, 0)) )
      return 0;
    then_block = c->value, arm = node_of(s, tree)->right_20;
    is_void = 1;
    if ( arm )
    {
      if ( !(c = take(s, INV_DRIVER_IS_VOID, arm, 0)) )
        return 0;
      is_void = c->value != 0;
    }
    if ( is_void )
    {
      if ( !aexp(s, then_block, arm, &then_block) )
        return 0;
    }
    else
    {
      const InvDriverCall *select;
      if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != arm )
        return 0;
      value_type = type->a;
      if ( !(c = take(s, INV_DRIVER_TYPE_CLASS, value_type, 0)) || !(select = take(s, INV_DRIVER_SELECT_RESULT, c->value, 0)) )
        return 0;
      if ( select->out )
      {
        via_pointer = 1;
        if ( !(c = take(s, INV_DRIVER_MAKE_POINTER, value_type, 0)) )
          return 0;
        pointer_type = c->b;
        if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, pointer_type, 0)) )
          return 0;
        result = c->value;
        if ( (got = address_of(s, arm, value_type, pointer_type, &arm)) != 1 )
          return got;
        if ( !assigned(s, result, arm, &store) || !aexp(s, then_block, store, &then_block) )
          return 0;
      }
      else
      {
        if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, value_type, 0)) )
          return 0;
        result = c->value;
        if ( !assigned(s, result, arm, &store) || !aexp(s, then_block, store, &then_block) )
          return 0;
      }
    }
    if ( !(c = take(s, INV_DRIVER_RECORD_EXISTING, then_block, 0)) )
      return 0;
    then_end = c->value;
    if ( !(c = take(s, INV_DRIVER_BBL_BEG, then_end, 0)) )
      return 0;
    else_block = c->value;
    if ( !(c = take(s, INV_DRIVER_JUMP_TARGET, test_jump, 0)) || c->b != else_block )
      return 0;
    arm = node_of(s, tree)->third_24, is_void = 1;
    if ( arm )
    {
      if ( !(c = take(s, INV_DRIVER_IS_VOID, arm, 0)) )
        return 0;
      is_void = c->value != 0;
    }
    if ( is_void )
    {
      if ( !aexp(s, else_block, arm, &else_block) )
        return 0;
    }
    else
    {
      const InvDriverCall *select;
      unsigned int result_copy, target;
      if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != arm )
        return 0;
      value_type = type->a;
      if ( !(c = take(s, INV_DRIVER_TYPE_CLASS, value_type, 0)) || !(select = take(s, INV_DRIVER_SELECT_RESULT, c->value, 0)) )
        return 0;
      if ( select->out )
      {
        unsigned int else_pointer_type;
        via_pointer = 1;
        if ( !(c = take(s, INV_DRIVER_MAKE_POINTER, value_type, 0)) )
          return 0;
        else_pointer_type = c->b;
        if ( !result )
        {
          if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, else_pointer_type, 0)) )
            return 0;
          result = c->value;
        }
        if ( !(c = take(s, INV_DRIVER_COPY_TREE, result, 0)) )
          return 0;
        result_copy = c->value;
        if ( !(c = take(s, INV_DRIVER_COPY8, result_copy, 0)) || c->b != else_pointer_type )
          return 0;
        if ( (got = address_of(s, arm, value_type, else_pointer_type, &arm)) != 1 )
          return got;
      }
      else
      {
        if ( !result )
        {
          if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, value_type, 0)) )
            return 0;
          result = c->value;
        }
        if ( !(c = take(s, INV_DRIVER_COPY_TREE, result, 0)) )
          return 0;
        result_copy = c->value;
        if ( !(c = take(s, INV_DRIVER_COPY8, result_copy, 0)) || c->b != value_type )
          return 0;
      }
      if ( !(c = take(s, INV_DRIVER_COPY_TREE, result_copy, 0)) )
        return 0;
      target = c->value;
      if ( !(c = take(s, INV_DRIVER_MAKE_ASSIGNMENT, 51, 0)) || c->b != target || c->c != arm || !aexp(s, else_block, c->value, &else_block) )
        return 0;
    }
    if ( !(c = take(s, INV_DRIVER_BBL_BEG, else_block, 0)) )
      return 0;
    after_block = c->value;
    if ( !(c = take(s, INV_DRIVER_JUMP_TARGET, then_end, 0)) || c->b != after_block )
      return 0;
    s->slot = continuation;
    if ( !via_pointer )
      return *value = result, 1;
    if ( !(c = take(s, INV_DRIVER_MAKE_INDIRECTION, result, 0)) )
      return 0;
    return *value = c->value, 1;
  }
}

int inv_split_conditional_values_member(unsigned int slot_before, unsigned int slot_after, const void *item, const void *tree, int parent_opcode,
                                        unsigned int changed_before, unsigned int changed_after, unsigned int value, const InvNodeBefore *before,
                                        int before_count, const InvNodeAt *fresh, int fresh_count, const InvDriverCall *calls, int count, void *work,
                                        unsigned int work_size)
{
  static SplitState s;
  unsigned int got = 0;
  int result, j;
  s.before = before, s.before_count = before_count, s.fresh = fresh, s.fresh_count = fresh_count, s.root = 0, s.pool = work, s.pool_count = 0;
  s.pool_max = (int)(work_size / sizeof(SplitNode)), s.calls = calls, s.count = count, s.k = 0, s.item = (unsigned int)item, s.slot = slot_before;
  s.changed = changed_before, s.written_count = 0, s.marked_count = 0;
  result = splitted(&s, (unsigned int)tree, parent_opcode, &got);
  if ( result == 1 )
  {
    result = s.k == count && got == value && s.slot == slot_after && s.changed == changed_after;
    for ( j = s.written_count - 1; result && j >= 0; --j )   /* (the last write of each field) */
    {
      int later, overwritten = 0;
      for ( later = j + 1; later < s.written_count; ++later )
        overwritten |= s.written[later][0] == s.written[j][0];
      result = overwritten || *(const unsigned int *)s.written[j][0] == s.written[j][1];
    }
  }
  tdestroy(s.root, kept);
  return result;
}
