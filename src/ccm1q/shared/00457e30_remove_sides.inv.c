/* Inverse of remove_sides (00457e30), from its code and its own recursion (a direct call: its
   records inline), parsed once in the code's order over the nodes as the code reads them: a
   model of the node words, set from the journal (the tree before the call, and the nodes each
   callee left: an evaluation's tree after eval_en, a constructor's result tree after it, a
   copy_words48's destination after it; the trace's first `record` records before each) and by
   the code's own field writes.  A node's pending effects (+0x10) are moved into the effects
   slot (a COMMA after those there: ccm1q_construct_49_50 49); a leaf (class 0x10) is 0.  A
   unary node: its operand cleared, then the node evaluated (eval_en) when that changed it; a
   pointer conversion (32) dissolved: its operand evaluated, retyped to it (its flag 4 and +0x2c
   kept) and copied over it; a void or effect-free one cleared again with its effects after it
   (backend_copy_expression_node, a COMMA); a scalar one (header_is_scalar, or in the C++
   dialect derivation_has_kind8) cleared and its value saved in a temporary (make_temporary,
   copy_expression_tree, make_assignment 51, COMMAs); others an internal error.  A conditional
   (96, 97): its test cleared (a logical not's operand, the not rebuilt: make_logical_not once,
   twice for +0x24 zero), its then and else values, each value with effects saved in a temporary
   (the else one sharing the then one's, retyped).  A COMMA: its head cleared with its effects
   after it, its tail into the slot; another binary node its right then left operand, evaluated
   when changed.  An assignment: its right side cleared (its left given), its left; a change
   evaluates it and clears it again with the effects pending; else a COMMA right side moves the
   assignment into its tail; a conditional one assigned to a simple address of a register type
   (is_simple_address, type_fits_register) assigns into both arms (backend_convert_expression_type,
   make_assignment); a plain assignment of a foldable leaf (is_foldable_leaf, not a bit field) or
   of a COMMA ending in one gives that value (same_type_class, the conversions) as its result;
   otherwise a simple address's copy is the result, a plain assignment's value goes through a
   temporary (none under a statement: its effects to the slot), another one's complex address
   held in a temporary (its variable's symbol marked +8: 0x400 without 0x800); the effects and
   the result after it.  A call (class 2) of a memory result type (its target's type stepped,
   ccm_header_base_step; backend_select_result_rule of its class) not assigned to a read is assigned to a temporary first and cleared again; its
   operands (both of an argument list 48) cleared, their effects saved; a value its parent keeps
   (class without 4, not void) saved in a temporary.  So the journal, the arguments and the
   trace give the value, the effects slot and the tree's words after (inv_remove_sides_member:
   1, 0, or -1 for the internal errors, opt_5e and a node no journal entry gives). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_5e_sides __asm__("DAT_004be69e");
extern char opt_50_sides __asm__("DAT_004be690");
extern char opt_62_sides __asm__("DAT_004be6a2");
extern unsigned char backend_opcode_class_flags_sides[98] __asm__("DAT_004bd5a0");

typedef struct { unsigned int pointer; InvNode node; } SidesNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, j;
  void *root;   /* (tsearch: the nodes' words now) */
  SidesNode *pool;
  int pool_count, pool_max, full;
  const InvDriverCall *calls;
  int count, k;
} SidesState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const SidesNode *)a)->pointer, y = ((const SidesNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static InvNode *node_of(SidesState *s, unsigned int pointer)
{
  SidesNode key, **found;
  key.pointer = pointer;
  found = tfind(&key, &s->root, compare_pointer);
  return found ? &(*found)->node : 0;
}

static int node_set(SidesState *s, unsigned int pointer, const InvNode *node)
{
  SidesNode **found;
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

/* the journal's nodes left before the next record */
static void synced(SidesState *s)
{
  for ( ; s->j < s->journal_count && s->journal[s->j].record <= s->k; ++s->j )
    if ( !node_set(s, s->journal[s->j].pointer, &s->journal[s->j].node) )
      s->full = 1;
}

/* the next record: of a kind and first argument (any: not compared), consumed */
static const InvDriverCall *take(SidesState *s, int kind, unsigned int a, int any)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return 0;
  c = &s->calls[s->k++];
  synced(s);
  return c;
}

/* copy_words8(destination, source): a node's (or a stack copy's) type words; destination 0 a
   stack copy, source 0 the stack copy `from` */
static int copied8(SidesState *s, unsigned int destination, unsigned int source, const InvDriverCall *from, const InvDriverCall **record)
{
  const InvDriverCall *c = take(s, INV_DRIVER_COPY8, destination, !destination);
  unsigned int words[2];
  InvNode *n;
  if ( !c || c->b != (source ? source : from->a) )
    return 0;
  if ( source && (n = node_of(s, source)) )
  {
    memcpy(words, &n->type, sizeof(words));
    if ( words[0] != c->c || words[1] != c->d )
      return 0;
  }
  else if ( !source && (from->c != c->c || from->d != c->d) )
    return 0;
  if ( destination )
  {
    if ( !(n = node_of(s, destination)) )
      return -1;
    words[0] = c->c, words[1] = c->d;
    memcpy(&n->type, words, sizeof(words));
  }
  *record = c;
  return 1;
}

/* copy_words48(destination, source): the destination's words after it (journal) the source's */
static int copied48(SidesState *s, unsigned int destination, unsigned int source)
{
  InvNode *from = node_of(s, source), *to, expected;
  const InvDriverCall *c;
  if ( !from )
    return -1;
  expected = *from;
  if ( !(c = take(s, INV_DRIVER_COPY48, destination, 0)) || c->b != source )
    return 0;
  if ( !(to = node_of(s, destination)) )
    return -1;
  return !memcmp(to, &expected, sizeof(expected));
}

static int construct(SidesState *s, unsigned int left, unsigned int right, unsigned int *value)
{
  const InvDriverCall *c = take(s, INV_DRIVER_CONSTRUCT, 0x40d010, 0);
  if ( !c || c->b != 49 || c->c != left || c->d != right )
    return 0;
  *value = c->value;
  return 1;
}

/* the effects slot gets an effect: a COMMA after those there, or the effect */
static int appended(SidesState *s, unsigned int *slot, unsigned int effect)
{
  if ( !*slot )
    return *slot = effect, 1;
  return construct(s, *slot, effect, slot);
}

static int made_assignment(SidesState *s, int opcode, unsigned int left, unsigned int right, unsigned int *value)
{
  const InvDriverCall *c = take(s, INV_DRIVER_MAKE_ASSIGNMENT, (unsigned int)opcode, 0);
  if ( !c || c->b != left || c->c != right )
    return 0;
  *value = c->value;
  return 1;
}

static int copied_tree(SidesState *s, unsigned int tree, unsigned int *value)
{
  const InvDriverCall *c = take(s, INV_DRIVER_COPY_TREE, tree, 0);
  if ( !c )
    return 0;
  *value = c->value;
  return 1;
}

/* make_assignment 51 of a copy of the temporary (copy_expression_tree) and a value */
static int assigned_to(SidesState *s, unsigned int temporary, unsigned int right, unsigned int *value)
{
  unsigned int copy;
  int got = copied_tree(s, temporary, &copy);
  return got == 1 ? made_assignment(s, 51, copy, right, value) : got;
}

static int converted(SidesState *s, int kind, unsigned int node, unsigned int type, unsigned int *value)
{
  const InvDriverCall *c = take(s, kind, node, 0);
  if ( !c || c->b != type )
    return 0;
  *value = c->value;
  return 1;
}

/* a value with effects saved: its type on the stack, a temporary of it (or the one there,
   retyped), the value assigned to it, the effects, then the temporary (or its copy) */
static int saved_value(SidesState *s, unsigned int value, unsigned int effects, unsigned int *temporary, int result_copy, unsigned int *out)
{
  const InvDriverCall *type, *c;
  unsigned int x, copy;
  int got;
  if ( (got = copied8(s, 0, value, 0, &type)) != 1 )
    return got;
  if ( *temporary )
  {
    if ( (got = copied8(s, *temporary, 0, type, &c)) != 1 )
      return got;
  }
  else
  {
    if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, type->a, 0)) )
      return 0;
    *temporary = c->value;
  }
  if ( (got = assigned_to(s, *temporary, value, &x)) != 1 || (got = construct(s, x, effects, &x)) != 1 )
    return got;
  if ( !result_copy )
    return construct(s, x, *temporary, out);
  if ( (got = copied_tree(s, *temporary, &copy)) != 1 )
    return got;
  return construct(s, x, copy, out);
}

static int removed(SidesState *s, unsigned int tree, unsigned int *slot, int parent_opcode, const unsigned int *assigned, int *value);

static int unary(SidesState *s, unsigned int tree, unsigned int *slot, int opcode, int *value)
{
  const InvDriverCall *c, *type;
  unsigned int operand = node_of(s, tree)->left_1c, effects = 0, rebuilt, temporary, copy;
  int got, inner, plain;
  InvNode *t, *o;
  if ( opcode != 32 )
  {
    if ( (got = removed(s, operand, slot, 4, 0, &inner)) != 1 )
      return got;
    if ( !inner )
      return *value = 0, 1;
    if ( !(c = take(s, INV_DRIVER_EVAL_EN, tree, 0)) )
      return 0;
    return *value = c->value != 0, 1;
  }
  if ( !take(s, INV_DRIVER_EVAL_EN, operand, 0) )
    return 0;
  if ( (got = copied8(s, 0, tree, 0, &type)) != 1 )
    return got;
  if ( !(t = node_of(s, tree)) || !(o = node_of(s, operand)) )
    return -1;
  if ( t->flags_08 & 4 )
    o->flags_08 |= 4, o->unknown_2c = t->unknown_2c;
  if ( (got = copied8(s, operand, 0, type, &c)) != 1 || (got = copied48(s, tree, operand)) != 1 )
    return got;
  if ( !(c = take(s, INV_DRIVER_IS_VOID, type->a, 0)) )
    return 0;
  if ( !(plain = c->value != 0) )
  {
    if ( !(c = take(s, INV_DRIVER_HAS_SIDE_EFFECTS, tree, 0)) )
      return 0;
    plain = !c->value;
  }
  if ( plain )
  {
    if ( (got = removed(s, tree, &effects, 4, 0, &inner)) != 1 )
      return got;
    if ( effects )
    {
      if ( !(c = take(s, INV_DRIVER_COPY_NODE, tree, 0)) )
        return 0;
      if ( (got = construct(s, c->value, effects, &rebuilt)) != 1 || (got = copied48(s, tree, rebuilt)) != 1 )
        return got;
    }
    return *value = 1, 1;
  }
  if ( !(c = take(s, INV_DRIVER_IS_SCALAR, type->a, 0)) )
    return 0;
  plain = c->value != 0;
  if ( !plain && opt_50_sides )
  {
    if ( !(c = take(s, INV_DRIVER_KIND8, type->a, 0)) )
      return 0;
    plain = c->value != 0;
  }
  if ( !plain )
    return -1;   /* (remove_sides: ECALLI agg / other: ccm_template_error) */
  if ( (got = removed(s, tree, &effects, 4, 0, &inner)) != 1 )
    return got;
  if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, type->a, 0)) )
    return 0;
  temporary = c->value;
  if ( !(c = take(s, INV_DRIVER_COPY_NODE, tree, 0)) )
    return 0;
  copy = c->value;
  if ( (got = assigned_to(s, temporary, copy, &rebuilt)) != 1 )
    return got;
  if ( effects && (got = construct(s, rebuilt, effects, &rebuilt)) != 1 )
    return got;
  if ( (got = construct(s, rebuilt, temporary, &rebuilt)) != 1 || (got = copied48(s, tree, rebuilt)) != 1 )
    return got;
  return *value = inner, 1;
}

static int conditional(SidesState *s, unsigned int tree, int opcode, int *value)
{
  const InvDriverCall *c;
  unsigned int operand, effects = 0, temporary = 0, test_sense, arm;
  InvNode *t, *o;
  int got, ignored;
  if ( opcode != 96 && opcode != 97 )
    return -1;   /* (remove_sides - unknown op) */
  operand = node_of(s, tree)->left_1c;
  if ( !(o = node_of(s, operand)) )
    return -1;
  if ( o->opcode_0a == 18 )
  {
    test_sense = o->third_24;
    if ( o->unknown_10 )
      return -1;   /* (remove_sides unexpected side) */
    operand = o->left_1c;
    if ( (got = removed(s, operand, &effects, 4, 0, &ignored)) != 1 )
      return got;
    if ( effects && (got = saved_value(s, operand, effects, &temporary, 0, &operand)) != 1 )
      return got;
    if ( !(c = take(s, INV_DRIVER_LOGICAL_NOT, operand, 0)) )
      return 0;
    operand = c->value;
    if ( !test_sense )
    {
      if ( !(c = take(s, INV_DRIVER_LOGICAL_NOT, operand, 0)) )
        return 0;
      operand = c->value;
    }
  }
  else
  {
    if ( (got = removed(s, operand, &effects, 4, 0, &ignored)) != 1 )
      return got;
    if ( effects && (got = saved_value(s, operand, effects, &temporary, 0, &operand)) != 1 )
      return got;
  }
  if ( !(t = node_of(s, tree)) )
    return -1;
  t->left_1c = operand, temporary = 0;
  if ( (arm = t->right_20) )
  {
    effects = 0;
    if ( (got = removed(s, arm, &effects, 4, 0, &ignored)) != 1 )
      return got;
    if ( effects && (got = saved_value(s, arm, effects, &temporary, 1, &arm)) != 1 )
      return got;
    if ( !(t = node_of(s, tree)) )
      return -1;
    t->right_20 = arm;
  }
  if ( (arm = node_of(s, tree)->third_24) )
  {
    effects = 0;
    if ( (got = removed(s, arm, &effects, 4, 0, &ignored)) != 1 )
      return got;
    if ( effects && (got = saved_value(s, arm, effects, &temporary, 1, &arm)) != 1 )
      return got;
    if ( !(t = node_of(s, tree)) )
      return -1;
    t->third_24 = arm;
  }
  return *value = 0, 1;
}

static int binary(SidesState *s, unsigned int tree, unsigned int *slot, int opcode, int *value)
{
  const InvDriverCall *c;
  unsigned int head, effects = 0, rebuilt;
  int got, left_changed, right_changed;
  if ( opcode == 49 )
  {
    if ( (got = removed(s, node_of(s, tree)->left_1c, &effects, 4, 0, &left_changed)) != 1 )
      return got;
    if ( effects )
    {
      head = node_of(s, tree)->left_1c;
      if ( !(c = take(s, INV_DRIVER_COPY_NODE, head, 0)) )
        return 0;
      if ( (got = construct(s, c->value, effects, &rebuilt)) != 1 || (got = copied48(s, head, rebuilt)) != 1 )
        return got;
      left_changed = 1;
    }
    if ( (got = removed(s, node_of(s, tree)->right_20, slot, 4, 0, &right_changed)) != 1 )
      return got;
  }
  else
  {
    if ( (got = removed(s, node_of(s, tree)->right_20, slot, 4, 0, &right_changed)) != 1 )
      return got;
    if ( (got = removed(s, node_of(s, tree)->left_1c, slot, 4, 0, &left_changed)) != 1 )
      return got;
  }
  if ( !(left_changed | right_changed) )
    return *value = 0, 1;
  if ( !(c = take(s, INV_DRIVER_EVAL_EN, tree, 0)) )
    return 0;
  return *value = c->value != 0, 1;
}

/* LABEL_128: the effects, then the result, after the assignment (COMMAs over its copy) */
static int finished(SidesState *s, unsigned int tree, unsigned int effects, unsigned int result, int changed, int *value)
{
  const InvDriverCall *c;
  unsigned int rebuilt;
  int got;
  if ( effects )
  {
    if ( !(c = take(s, INV_DRIVER_COPY_NODE, tree, 0)) )
      return 0;
    if ( (got = construct(s, c->value, effects, &rebuilt)) != 1 || (got = copied48(s, tree, rebuilt)) != 1 )
      return got;
  }
  if ( result )
  {
    if ( !(c = take(s, INV_DRIVER_COPY_NODE, tree, 0)) )
      return 0;
    if ( (got = construct(s, c->value, result, &rebuilt)) != 1 || (got = copied48(s, tree, rebuilt)) != 1 )
      return got;
  }
  return *value = changed, 1;
}

/* a kept value (a foldable leaf, or a COMMA's): of the left's class, then of the assignment's */
static int kept_value(SidesState *s, unsigned int tree, unsigned int first, unsigned int kept_node, unsigned int effects, int *value)
{
  const InvDriverCall *c;
  unsigned int result, copy;
  int got;
  InvNode *t;
  if ( !(c = take(s, INV_DRIVER_SAME_CLASS, first, 0)) || c->b != kept_node )
    return 0;
  if ( c->value )
  {
    if ( (got = copied_tree(s, kept_node, &result)) != 1 )
      return got;
  }
  else if ( (got = copied_tree(s, kept_node, &copy)) != 1 || (got = converted(s, INV_DRIVER_CONVERT, copy, first, &result)) != 1 )
    return got;
  if ( !(c = take(s, INV_DRIVER_SAME_CLASS, result, 0)) || c->b != tree )
    return 0;
  if ( !c->value )
  {
    if ( !(t = node_of(s, tree)) )
      return -1;
    if ( (got = converted(s, t->flags_08 & 4 ? INV_DRIVER_CONVERT_FOR_ADDRESS : INV_DRIVER_CONVERT, result, tree, &result)) != 1 )
      return got;
  }
  return finished(s, tree, effects, result, 1, value);
}

static int assignment(SidesState *s, unsigned int tree, unsigned int *slot, int opcode, int parent_opcode, const unsigned int *assigned, int *value)
{
  const InvDriverCall *c, *type, *left_type, *target_type;
  unsigned int effects = 0, second, first, result = 0, tail, copy, rebuilt, address, temporary;
  int got, changed, also, right_opcode;
  InvNode *t = node_of(s, tree), *n;
  second = t->right_20, first = t->left_1c;
  if ( (got = removed(s, second, &effects, opcode, &first, &changed)) != 1 || (got = removed(s, first, &effects, 4, 0, &also)) != 1 )
    return got;
  if ( (changed |= also) )
  {
    if ( !(c = take(s, INV_DRIVER_EVAL_EN, tree, 0)) )
      return 0;
    changed = c->value != 0;
    if ( !(t = node_of(s, tree)) )
      return -1;
    t->unknown_10 = effects;
    if ( (got = removed(s, tree, slot, parent_opcode, assigned, &also)) != 1 )
      return got;
    return *value = changed | also, 1;
  }
  if ( !(t = node_of(s, tree)) || !(n = node_of(s, second = t->right_20)) )
    return -1;
  first = t->left_1c, right_opcode = (signed char)n->opcode_0a;
  if ( right_opcode == 49 )
  {
    const InvDriverCall *assignment_type, *right_type;
    if ( (got = copied8(s, 0, tree, 0, &assignment_type)) != 1 || (got = copied8(s, 0, second, 0, &right_type)) != 1 )
      return got;
    tail = node_of(s, second)->right_20;
    if ( (got = copied8(s, tail, 0, right_type, &c)) != 1 )
      return got;
    if ( !(c = take(s, INV_DRIVER_COPY_NODE, tree, 0)) )
      return 0;
    if ( !(n = node_of(s, copy = c->value)) )
      return -1;
    n->right_20 = tail;
    if ( effects && (got = appended(s, slot, effects)) != 1 )
      return got;
    node_of(s, second)->right_20 = copy;
    if ( (got = copied8(s, second, 0, assignment_type, &c)) != 1 || (got = copied48(s, tree, second)) != 1 )
      return got;
    return removed(s, tail, slot, parent_opcode, assigned, value);
  }
  if ( (right_opcode == 96 || right_opcode == 97) && opcode != 55 && opcode != 56 )
  {
    if ( !(c = take(s, INV_DRIVER_SIMPLE_ADDRESS, first, 0)) )
      return 0;
    if ( c->value )
    {
      if ( (got = copied8(s, 0, tree, 0, &type)) != 1 )
        return got;
      if ( !(c = take(s, INV_DRIVER_FITS_REGISTER, type->a, 0)) )
        return 0;
      if ( c->value )
      {
        unsigned int then_converted, else_converted, left_copy;
        if ( (got = copied8(s, 0, first, 0, &left_type)) != 1 || (got = copied8(s, 0, second, 0, &target_type)) != 1 )
          return got;
        if ( (got = converted(s, INV_DRIVER_CONVERT, node_of(s, second)->right_20, target_type->a, &then_converted)) != 1
             || (got = copied_tree(s, first, &left_copy)) != 1 || (got = made_assignment(s, opcode, left_copy, then_converted, &rebuilt)) != 1 )
          return got;
        node_of(s, second)->right_20 = rebuilt;
        if ( (got = converted(s, INV_DRIVER_CONVERT, node_of(s, second)->third_24, target_type->a, &else_converted)) != 1
             || (got = made_assignment(s, opcode, first, else_converted, &rebuilt)) != 1 )
          return got;
        node_of(s, second)->third_24 = rebuilt;
        if ( (got = converted(s, INV_DRIVER_CONVERT, second, left_type->a, &rebuilt)) != 1 )
          return got;
        if ( effects && (got = appended(s, slot, effects)) != 1 )
          return got;
        if ( (got = copied48(s, tree, rebuilt)) != 1 )
          return got;
        return *value = 0, 1;
      }
    }
  }
  if ( opcode == 51 )
  {
    if ( !(c = take(s, INV_DRIVER_FOLDABLE_LEAF, second, 0)) )
      return 0;
    if ( c->value )
    {
      if ( !(c = take(s, INV_DRIVER_IS_BIT_FIELD, tree, 0)) )
        return 0;
      if ( !c->value )
        return kept_value(s, tree, first, second, effects, value);
    }
    if ( !(c = take(s, INV_DRIVER_IS_BIT_FIELD, tree, 0)) )
      return 0;
    if ( !c->value && node_of(s, second)->opcode_0a == 49 )
    {
      tail = node_of(s, second)->right_20;
      if ( !(c = take(s, INV_DRIVER_FOLDABLE_LEAF, tail, 0)) )
        return 0;
      if ( c->value )
        return kept_value(s, tree, first, tail, effects, value);
    }
  }
  if ( (got = copied8(s, 0, tree, 0, &type)) != 1 )
    return got;
  if ( !(c = take(s, INV_DRIVER_SIMPLE_ADDRESS, first, 0)) )
    return 0;
  if ( c->value )
  {
    if ( !(c = take(s, INV_DRIVER_SAME_CLASS, first, 0)) || c->b != type->a )
      return 0;
    if ( c->value )
    {
      if ( (effects || !opt_62_sides) && (got = copied_tree(s, first, &result)) != 1 )
        return got;
    }
    else if ( (got = copied_tree(s, first, &copy)) != 1
              || (got = converted(s, node_of(s, tree)->flags_08 & 4 ? INV_DRIVER_CONVERT_FOR_ADDRESS : INV_DRIVER_CONVERT, copy, type->a, &result)) != 1 )
      return got;
    return finished(s, tree, effects, result, 0, value);
  }
  if ( opcode == 51 )
  {
    unsigned int store_copy, load_copy, store, load;
    if ( parent_opcode == 4 )
    {
      if ( effects && (got = appended(s, slot, effects)) != 1 )
        return got;
      return *value = 0, 1;
    }
    if ( (got = copied8(s, 0, tree, 0, &type)) != 1 )
      return got;
    if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, type->a, 0)) )
      return 0;
    result = c->value;
    if ( (got = copied_tree(s, result, &store_copy)) != 1 || (got = copied8(s, store_copy, second, 0, &c)) != 1
         || (got = made_assignment(s, 51, store_copy, second, &store)) != 1 )
      return got;
    if ( (got = copied8(s, 0, first, 0, &c)) != 1 || (got = copied_tree(s, result, &load_copy)) != 1 || (got = copied8(s, load_copy, first, 0, &c)) != 1
         || (got = made_assignment(s, 51, first, load_copy, &load)) != 1 )
      return got;
    if ( (got = construct(s, store, load, &rebuilt)) != 1 || (got = copied48(s, tree, rebuilt)) != 1 )
      return got;
    return finished(s, tree, effects, result, 0, value);
  }
  if ( !effects )
    return *value = 0, 1;
  if ( !(n = node_of(s, first)) || !(n = node_of(s, address = n->left_1c)) )
    return -1;
  if ( n->opcode_0a == 9 && (*(const unsigned int *)(n->left_1c + 8) & 0xc00) != 0x400 )   /* (the variable's symbol marked) */
    return 0;
  if ( (got = copied8(s, 0, address, 0, &type)) != 1 )
    return got;
  if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, type->a, 0)) )
    return 0;
  temporary = c->value;
  if ( (got = assigned_to(s, temporary, address, &rebuilt)) != 1 )
    return got;
  if ( !(c = take(s, INV_DRIVER_COPY_NODE, tree, 0)) )
    return 0;
  if ( (got = construct(s, rebuilt, c->value, &rebuilt)) != 1 || (got = copied48(s, tree, rebuilt)) != 1 )
    return got;
  if ( !(n = node_of(s, first)) )
    return -1;
  n->left_1c = temporary;
  if ( (got = copied8(s, 0, tree, 0, &type)) != 1 || (got = copied_tree(s, first, &result)) != 1 )
    return got;
  if ( !(c = take(s, INV_DRIVER_SAME_CLASS, type->a, 0)) || c->b != result )
    return 0;
  if ( !c->value
       && (got = converted(s, node_of(s, tree)->flags_08 & 4 ? INV_DRIVER_CONVERT_FOR_ADDRESS : INV_DRIVER_CONVERT, result, type->a, &result)) != 1 )
    return got;
  return finished(s, tree, effects, result, 0, value);
}

static int call(SidesState *s, unsigned int tree, unsigned int *slot, int opcode, int parent_opcode, const unsigned int *assigned, int *value)
{
  const InvDriverCall *c, *type;
  unsigned int operand, operand_effects = 0, left_effects = 0, rebuilt, temporary;
  int got, ignored, memory_check = 1;
  InvNode *t = node_of(s, tree), *n;
  if ( parent_opcode == 51 && assigned )
  {
    if ( !(n = node_of(s, *assigned)) )
      return -1;
    memory_check = n->opcode_0a != 19;
  }
  if ( memory_check )
  {
    unsigned int destination;
    if ( (got = copied8(s, 0, opcode == 31 ? t->left_1c : t->right_20, 0, &type)) != 1 )
      return got;
    if ( !(c = take(s, INV_DRIVER_BASE_STEP, type->a, 0)) )   /* (ccm_header_base_step's result on the stack) */
      return 0;
    destination = c->b;
    if ( !(c = take(s, INV_DRIVER_IS_VOID, destination, 0)) )
      return 0;
    if ( !c->value )
    {
      if ( !(c = take(s, INV_DRIVER_TYPE_CLASS, destination, 0)) || !(c = take(s, INV_DRIVER_SELECT_RESULT, c->value, 0)) )
        return 0;
      if ( c->out && opcode != 59 )
      {
        if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, destination, 0)) )
          return 0;
        temporary = c->value;
        if ( !(c = take(s, INV_DRIVER_COPY_NODE, tree, 0)) )
          return 0;
        if ( (got = assigned_to(s, temporary, c->value, &rebuilt)) != 1 || (got = copied48(s, tree, rebuilt)) != 1 )
          return got;
        return removed(s, tree, slot, parent_opcode, assigned, value);
      }
    }
  }
  if ( opcode == 48 )
  {
    unsigned int left = node_of(s, tree)->left_1c;
    if ( (got = removed(s, left, &left_effects, 4, 0, &ignored)) != 1 )
      return got;
    if ( left_effects )
    {
      if ( (got = copied8(s, 0, left_effects, 0, &type)) != 1 )
        return got;
      if ( !(c = take(s, INV_DRIVER_COPY_NODE, left, 0)) )
        return 0;
      rebuilt = c->value;
      if ( !(c = take(s, INV_DRIVER_MAKE_NODE, 0x31, 0)) || c->b != rebuilt || c->c != left_effects || c->d != type->a )
        return 0;
      if ( (got = copied48(s, left, c->value)) != 1 )
        return got;
    }
    operand = node_of(s, tree)->right_20;
    if ( (got = removed(s, operand, &operand_effects, 4, 0, &ignored)) != 1 )
      return got;
    if ( !operand_effects && !left_effects )
      return *value = 0, 1;
  }
  else
  {
    operand = node_of(s, tree)->left_1c;
    if ( (got = removed(s, operand, &operand_effects, 4, 0, &ignored)) != 1 )
      return got;
    if ( !operand_effects )
      return *value = 0, 1;
  }
  if ( operand_effects )
  {
    unsigned int operand_value;
    if ( !(n = node_of(s, operand)) )
      return -1;
    operand_value = n->left_1c, temporary = 0;
    if ( (got = saved_value(s, operand_value, operand_effects, &temporary, 0, &operand_value)) != 1 )
      return got;
    node_of(s, operand)->left_1c = operand_value;
  }
  if ( !(t = node_of(s, tree)) )
    return -1;
  if ( opcode == 48 )
    t->right_20 = operand;
  else
    t->left_1c = operand;
  if ( !(backend_opcode_class_flags_sides[parent_opcode] & 4) )
  {
    if ( !(c = take(s, INV_DRIVER_IS_VOID, tree, 0)) )
      return 0;
    if ( !c->value )
    {
      if ( !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, tree, 0)) )
        return 0;
      temporary = c->value;
      if ( !(c = take(s, INV_DRIVER_COPY_NODE, tree, 0)) )
        return 0;
      if ( (got = assigned_to(s, temporary, c->value, &rebuilt)) != 1 || (got = construct(s, rebuilt, temporary, &rebuilt)) != 1
           || (got = copied48(s, tree, rebuilt)) != 1 )
        return got;
    }
  }
  return *value = 0, 1;
}

static int removed(SidesState *s, unsigned int tree, unsigned int *slot, int parent_opcode, const unsigned int *assigned, int *value)
{
  InvNode *t;
  int opcode, flags, got;
  if ( opt_5e_sides || s->full || !(t = node_of(s, tree)) )
    return -1;   /* (opt_5e: the dump) */
  if ( t->unknown_10 )   /* (its pending effects into the slot) */
  {
    if ( (got = appended(s, slot, t->unknown_10)) != 1 )
      return got;
    if ( !(t = node_of(s, tree)) )
      return -1;
    t->unknown_10 = 0;
  }
  opcode = (signed char)t->opcode_0a, flags = backend_opcode_class_flags_sides[opcode];
  if ( flags & 0x10 )
    return *value = 0, 1;
  if ( flags & 2 )
    return call(s, tree, slot, opcode, parent_opcode, assigned, value);
  if ( flags & 0x20 )
    return unary(s, tree, slot, opcode, value);
  if ( !(flags & 0x40) )
    return conditional(s, tree, opcode, value);
  if ( !(flags & 4) )
    return binary(s, tree, slot, opcode, value);
  return assignment(s, tree, slot, opcode, parent_opcode, assigned, value);
}

int inv_remove_sides_member(const void *tree, unsigned int effects_before, unsigned int effects_after, int parent_opcode, const unsigned int *assigned_slot,
                            const InvNodeAt *journal, int journal_count, int value, const InvDriverCall *calls, int count, void *work, unsigned int work_size,
                            const InvNode *tree_after)
{
  SidesState s;
  unsigned int slot = effects_before, first = assigned_slot ? *assigned_slot : 0;
  int got = 0, result;
  InvNode *t;
  s.journal = journal, s.journal_count = journal_count, s.j = 0, s.root = 0;
  s.pool = work, s.pool_count = 0, s.pool_max = (int)(work_size / sizeof(SidesNode)), s.full = 0;
  s.calls = calls, s.count = count, s.k = 0;
  synced(&s);
  result = removed(&s, (unsigned int)tree, &slot, parent_opcode, assigned_slot ? &first : 0, &got);
  t = node_of(&s, (unsigned int)tree);
  if ( result == 1 )
    result = s.full ? -1 : s.k == count && got == value && slot == effects_after && t && !memcmp(t, tree_after, sizeof(*t));
  tdestroy(s.root, kept);
  return result;
}

/* The generating chain's side (phase 12.2 task 12): bb_aen_blk 00407e21 (and bb_ebcc 00408da0, bb_eret 00409125, bb_esw
   00409379) give every statement tree to remove_sides with the effects split off; its assignment branch (class 0x40 and
   4: no leaf, call or unary) moves an assignment below the statement's root into the effects slot, its place the value
   (the variable's read, the assigned leaf or a temporary), and the effects become actions of their own.  So an action
   tree codexp 00421c63 gets has an assignment only at its root: a preimage with one below it is no tree the front end
   gives (traced: the original compiler trace analysis/phase12/traces/nested-assignments-v1.txt, the
   parsed actions: `x = (y += 2)` as `y += 2` and `x = y`).  1 when it fits.  O(nodes) */
static int foldable_leaf(const InvGenNode *n)   /* (is_foldable_leaf 0043db40 on a generated node: an integer or
                                                   pointer CONST, a VAR, an address) */
{
  return (n->opcode == 8 && (n->classes & ~0x300u)) || n->opcode == 9 || n->opcode == 12 || n->opcode == 13;
}
/* (an assignment below the root but the kept leaf assignment, above.  O(nodes)) */
static int assignment_below(const InvGenTree *t, int i, int root)
{
  const InvGenNode *n;
  unsigned int flags;
  int operand_root;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  flags = n->opcode >= 0 && n->opcode < 98 ? backend_opcode_class_flags_sides[n->opcode] : 0;
  if ( root && n->opcode == 51 && n->right >= 0 && t->node[n->right].opcode == 51 && t->node[n->right].right >= 0
       && foldable_leaf(&t->node[t->node[n->right].right]) && !inv_rules_off("remove_sides_kept_leaf_assignment") )
    return assignment_below(t, n->left, 0) || assignment_below(t, t->node[n->right].left, 0);   /* (the root assignment's
                    value an assignment of a foldable leaf (is_foldable_leaf 0043db40): remove_sides keeps it in place,
                    COMMA(the assignment, the leaf) (00457e30_remove_sides.c 395-413, LABEL_128), the root's pair one
                    action: `a = b = c = d = e = 0` gives e, d, c their own actions and `a = (b = 0)`, the forward's own
                    trees at split_calls (the original compiler trace analysis/phase12/traces/leaf-chain-v1.txt);
                    the recorded example's TILTX, TILTY) */
  if ( !root && !(flags & 0x32) && (flags & 0x44) == 0x44 )
    return 1;
  /* (a unary node's operand (class 0x20, not 32) remove_sides walks with parent 4, as a statement's root: an assignment
     there stays, `if ( !(m = f()) )` one condition; traced: the original compiler trace
     analysis/phase12/traces/cond-assignment-v1.txt) */
  operand_root = (flags & 0x20) && n->opcode != 32;
  return assignment_below(t, n->left, operand_root) || assignment_below(t, n->right, 0);
}
int inv_remove_sides_fits(const InvGenTree *t)
{
  return !assignment_below(t, t->root, 1);
}

/* The generating direction (the decompiler, Phase 12 task 12): remove_sides' temporaries taken back.  A call of a
   memory result type (a double's, a structure's) its parent keeps is assigned to a temporary first (make_temporary
   00455624, make_assignment 51; above: "a call (class 2) of a memory result type ... assigned to a temporary first"),
   and the parent reads the temporary: bb_ebcc 00408da0 at its line 85 (remove_sides of a condition, flag 4: the
   effects split off before the branch) and an expression action's.  So at a statement's front trees (after
   inv_repl_auto: the temporary an anonymous frame slot's variable, INV_TEMPORARY) a call's value is remove_sides' form
   when it is the assignment INDIRECT(VAR temporary) = CALL (or the ARGUMENT_SEQUENCE inv_split_calls_ids made of it
   with its pushes): inv_remove_sides_value 1, else 0.  In a condition the assignment is a COMMA's head that
   hoist_comma_effects 004593cb adds to the block before the branch (bb_aen_blk 00407e21).  O(1) */
int inv_remove_sides_value(const InvTree *t)
{
  const InvTreeNode *a, *l;
  if ( t->root < 0 || (a = &t->node[t->root])->opcode != OP_ASSIGN || a->left < 0 || a->right < 0 )
    return 0;
  l = &t->node[a->left];
  return l->opcode == OP_INDIRECT && l->left >= 0 && t->node[l->left].opcode == OP_VARIABLE
         && (t->node[l->left].value & 0xff000000) == INV_TEMPORARY
         && (t->node[a->right].opcode == OP_CALL || t->node[a->right].opcode == OP_ARGUMENT_SEQUENCE);
}

/* the temporary a tree reads (INDIRECT(VAR temporary)) below node i: the INDIRECT's index, -1 none.  O(nodes) */
static int sides_read(const InvTree *t, int i, int temporary)
{
  int k;
  if ( i < 0 )
    return -1;
  if ( t->node[i].opcode == OP_INDIRECT && t->node[i].left >= 0 && t->node[t->node[i].left].opcode == OP_VARIABLE
       && t->node[t->node[i].left].value == temporary )
    return i;
  return (k = sides_read(t, t->node[i].left, temporary)) >= 0 ? k : sides_read(t, t->node[i].right, temporary);
}

/* t's subtree i into out, its node `at` replaced by the value's subtree v.  The new index, -1 full.  O(nodes) */
static int sides_substituted(InvTree *out, const InvTree *t, int i, int at, const InvTree *value, int v)
{
  const InvTreeNode *n = &t->node[i];
  int l, r;
  if ( i == at )
    return inv_make_binary_folded_tree_copy_into(out, value, v);
  l = n->left >= 0 ? sides_substituted(out, t, n->left, at, value, v) : -1;
  r = n->right >= 0 ? sides_substituted(out, t, n->right, at, value, v) : -1;
  if ( (n->left >= 0 && l < 0) || (n->right >= 0 && r < 0) )
    return -1;
  return inv_inst_tree_add_like(out, n, l, r);
}

/* (node x's parent below node i, -1 none.  O(nodes)) */
static int sides_parent(const InvTree *t, int i, int x)
{
  int k;
  if ( i < 0 )
    return -1;
  if ( t->node[i].left == x || t->node[i].right == x )
    return i;
  return (k = sides_parent(t, t->node[i].left, x)) >= 0 ? k : sides_parent(t, t->node[i].right, x);
}
/* (a side effect below node i: a call, an argument list, a comma, an assignment.  O(nodes)) */
static int sides_effect(const InvTree *t, int i)
{
  int op;
  if ( i < 0 )
    return 0;
  op = t->node[i].opcode;
  if ( op == OP_CALL || op == OP_CALL_VALUE || op == OP_ARGUMENT_SEQUENCE || op == OP_COMMA || op == OP_COMMA_VALUE
       || (op >= OP_ASSIGN && op <= OP_MOD_ASSIGN) || (op >= OP_RSHIFT_ASSIGN && op <= OP_OR_ASSIGN) )
    return 1;
  return sides_effect(t, t->node[i].left) || sides_effect(t, t->node[i].right);
}
/* (calls standing between a temporary's assignment k and its reader j, each a value nobody reads: remove_sides 00457e30
   splits a COMMA's left operand off in the evaluation order, so `modf(...) * (init(10), 410.0)` gives t = modf(...),
   init(10), then the product of t; merging t alone would print the calls first.  When every tree between is a bare
   call and the read is a binary operation's left operand whose right one has no effect, the reader with that right
   operand under the calls' COMMAs (in their order) into *out: its root, -1 none.  Traced:
   the original compiler trace analysis/phase12/traces/comma-calls-v1.txt; the recorded example.
   O((j - k) x nodes)) */
static int comma_calls(InvTree *out, const InvTree *trees, int k, int j, int at)
{
  static InvTree calls;
  const InvTree *r = &trees[j];
  int p = sides_parent(r, r->root, at), right, m, x;
  if ( inv_rules_off("remove_sides_comma_calls") || j <= k + 1 || p < 0 || r->node[p].left != at || (right = r->node[p].right) < 0
       || sides_effect(r, right) || r->node[p].opcode < OP_ADD || r->node[p].opcode > OP_OR )
    return -1;
  for ( m = k + 1; m < j; ++m )
    if ( trees[m].root < 0 || (trees[m].node[trees[m].root].opcode != OP_CALL && trees[m].node[trees[m].root].opcode != OP_ARGUMENT_SEQUENCE) )
      return -1;   /* (a call with its arguments, split_calls inverted: 48 over the list and the function) */
  calls.count = 0;
  x = inv_make_binary_folded_tree_copy_into(&calls, r, right);
  for ( m = j - 1; m > k && x >= 0; --m )
  {
    int c = inv_make_binary_folded_tree_copy_into(&calls, &trees[m], trees[m].root);
    x = c < 0 ? -1 : inv_inst_tree_add(&calls, OP_COMMA, calls.node[x].kind, 0, c, x);
  }
  if ( x < 0 )
    return -1;
  calls.root = x, out->count = 0;
  return out->root = sides_substituted(out, r, r->root, right, &calls, x);
}

/* (a temporary: the core's anonymous one, INV_TEMPORARY, or mkinter 00455682's "_t_<n>", class 96 with flag 0x400000,
   as the front end's trees have it.  O(1)) */
static int sides_temporary(int value)
{
  return (value & 0xff000000) == INV_TEMPORARY
         || (inv_ccm_symbol_text_known(value) && (*(const int *)(value + 8) & 0x400000) && *(const signed char *)(value + 20) == 96);
}

/* remove_sides' postfix split (00457e30, a scalar node with pending effects: its value saved in a temporary, the effects
   after it): t = v then v += c (or v -= c) of the same variable by a constant; the temporary, else 0.  O(1) */
static int postfix_split(const InvTree *value, const InvTree *effect)
{
  const InvTreeNode *a, *t, *x, *e, *v;
  if ( value->root < 0 || effect->root < 0 || (a = &value->node[value->root])->opcode != OP_ASSIGN || a->left < 0 || a->right < 0 )
    return 0;
  t = &value->node[a->left], x = &value->node[a->right], e = &effect->node[effect->root];
  if ( t->opcode != OP_INDIRECT || t->left < 0 || value->node[t->left].opcode != OP_VARIABLE || !sides_temporary(value->node[t->left].value)
       || x->opcode != OP_INDIRECT || x->left < 0 || value->node[x->left].opcode != OP_VARIABLE
       || (e->opcode != OP_ADD_ASSIGN && e->opcode != OP_SUB_ASSIGN) || e->left < 0 || e->right < 0 || effect->node[e->right].opcode != OP_CONST
       || (v = &effect->node[e->left])->opcode != OP_INDIRECT || v->left < 0 || effect->node[v->left].opcode != OP_VARIABLE
       || effect->node[v->left].value != value->node[x->left].value )
    return 0;
  return value->node[t->left].value;
}

/* (an assignment to the local v below node i (ASSIGN or an operator assignment of INDIRECT(VAR v)): 1.  O(nodes)) */
static int sides_writes(const InvTree *t, int i, int v)
{
  const InvTreeNode *n;
  if ( i < 0 )
    return 0;
  n = &t->node[i];
  if ( (n->opcode == OP_ASSIGN || (n->opcode >= OP_ADD_ASSIGN && n->opcode <= OP_MOD_ASSIGN) || (n->opcode >= OP_RSHIFT_ASSIGN && n->opcode <= OP_OR_ASSIGN))
       && n->left >= 0 && sides_read(t, n->left, v) == n->left )
    return 1;
  return sides_writes(t, n->left, v) || sides_writes(t, n->right, v);
}

/* a local's constant assignment remove_sides 00457e30 left inside the next action's expression (switch
   remove_sides_nested_constant): `*p = checksum = 0x53` stores the local and reads it back (MOVEQ.L #0x53,D6 / CLR.W D0
   / MOVE.B D6,D0), where the separate `checksum = 0x53; *p = checksum;` has fold_constants 004436fc substitute the
   constant into the block's later read (MOVE.W #0x53,(A5)); so a local's assignment of a constant (INDIRECT(VAR v), a
   constant no address) followed in the statement (the caller's ids: one statement, one block; a label starts another,
   the recorded example's `cn = 1` before its loop; a tail copy's statements each one, INV_STATEMENT_PART) by a tree reading v and not assigning it is that tree's: its read
   (the first) the assignment.  Traced: the original compiler trace analysis/phase12/traces/
   nested-constant-v1.txt (the recorded example).  The read's index in next, else -1.  O(nodes) */
static int nested_constant(const InvTree *assign, const InvTree *next)
{
  const InvTreeNode *a, *x;
  int v;
  if ( assign->root < 0 || next->root < 0 || (a = &assign->node[assign->root])->opcode != OP_ASSIGN || a->left < 0 || a->right < 0 )
    return -1;
  x = &assign->node[a->left];
  if ( x->opcode != OP_INDIRECT || x->left < 0 || assign->node[x->left].opcode != OP_VARIABLE || sides_temporary(v = assign->node[x->left].value)
       || assign->node[a->right].opcode != OP_CONST || (assign->node[a->right].flags & 8) || sides_writes(next, next->root, v) )
    return -1;
  return sides_read(next, next->root, v);
}

/* (two leaves alike: one constant's value, no address mark.  O(1)) */
static int same_leaf(const InvTree *t, int i, const InvTree *u, int j)
{
  return i >= 0 && j >= 0 && t->node[i].opcode == OP_CONST && u->node[j].opcode == OP_CONST && t->node[i].value == u->node[j].value
         && !(t->node[i].flags & 8) && !(u->node[j].flags & 8);
}
/* (an assignment chain's links taken back, remove_sides_kept_leaf_assignment's statement: its last tree the kept root
   pair ASSIGN(a, ASSIGN(b, leaf)), the trees before it in the statement ASSIGN(x, the same leaf) the chain's inner links
   remove_sides split off, innermost first (00457e30_remove_sides.c 395-413: each link's value the leaf, its effect the
   assignment; the original compiler trace `a = b = c = d = e = 0` gives e, d, c, then a = (b = 0)): the links
   nested back under b, the first innermost.  The first link's index (the run [first, k)), -1 none.  O(links x nodes)) */
static int chain_links(const InvTree *trees, const int *ids, int k)
{
  const InvTreeNode *p = trees[k].root >= 0 ? &trees[k].node[trees[k].root] : 0, *q;
  int first = k, leaf;
  if ( !p || p->opcode != OP_ASSIGN || p->right < 0 || (q = &trees[k].node[p->right])->opcode != OP_ASSIGN || q->right < 0 )
    return -1;
  leaf = q->right;
  while ( first > 0 && (!ids || (ids[first - 1] & INV_STATEMENT_PART) == (ids[k] & INV_STATEMENT_PART)) && trees[first - 1].root >= 0
          && trees[first - 1].node[trees[first - 1].root].opcode == OP_ASSIGN && trees[first - 1].node[trees[first - 1].root].left >= 0
          && same_leaf(&trees[first - 1], trees[first - 1].node[trees[first - 1].root].right, &trees[k], leaf) )
    --first;
  return first < k ? first : -1;
}
/* (the chain itself: ASSIGN(a, ASSIGN(b, ASSIGN(links[last], ... ASSIGN(links[first], leaf))))).  The new root, -1
   full.  O(links x nodes) */
static int chain_nested(InvTree *out, const InvTree *trees, int first, int k)
{
  const InvTree *pair = &trees[k];
  const InvTreeNode *p = &pair->node[pair->root], *q = &pair->node[p->right];
  int chain = inv_make_binary_folded_tree_copy_into(out, pair, q->right), j, l;
  for ( j = first; j < k && chain >= 0; ++j )
  {
    const InvTreeNode *r = &trees[j].node[trees[j].root];
    chain = (l = inv_make_binary_folded_tree_copy_into(out, &trees[j], r->left)) < 0 ? -1 : inv_inst_tree_add(out, OP_ASSIGN, r->kind, 0, l, chain);
  }
  if ( chain < 0 || (l = inv_make_binary_folded_tree_copy_into(out, pair, q->left)) < 0
       || (chain = inv_inst_tree_add(out, OP_ASSIGN, q->kind, 0, l, chain)) < 0 || (l = inv_make_binary_folded_tree_copy_into(out, pair, p->left)) < 0 )
    return -1;
  return inv_inst_tree_add(out, OP_ASSIGN, p->kind, 0, l, chain);
}

/* The generating direction: a loop test's assignment taken back into its condition.  remove_sides 00457e30 hoists an
   assignment to a simple address inside an expression into the side effects before it, the expression then reading
   the variable (00457e30_remove_sides.c 424-430: is_simple_address, the result the left operand's copy; LABEL_128:
   COMMA(the assignment, that read)): `while (i < (temp = XSize * YSize))` is the action temp = XSize * YSize, then the
   test i < temp, which a loop's test statement can only hold in its condition.  assign ASSIGN(INDIRECT(VAR v), e) of a
   variable no temporary (the comparison's own operand), cond reading v and not assigning it: out the condition with
   its first read of v the assignment.  1 done, 0 not that shape, -1 full.  Traced: the original compiler trace
   analysis/phase12/traces/loop-assign-v1.txt (the nested and the comma forms alike, the recorded example's `CMP.L D2,D7`); switch
   remove_sides_nested_assignment.  O(nodes) */
int inv_remove_sides_nested_assignment(const InvTree *assign, const InvTree *cond, InvTree *out)
{
  const InvTreeNode *a, *x;
  int v, at;
  if ( inv_rules_off("remove_sides_nested_assignment") || assign->root < 0 || cond->root < 0
       || (a = &assign->node[assign->root])->opcode != OP_ASSIGN || a->left < 0 || a->right < 0 )
    return 0;
  x = &assign->node[a->left];
  if ( x->opcode != OP_INDIRECT || x->left < 0 || assign->node[x->left].opcode != OP_VARIABLE || sides_temporary(v = assign->node[x->left].value)
       || sides_writes(cond, cond->root, v) || (at = sides_read(cond, cond->root, v)) < 0 )
    return 0;
  out->count = 0;
  return (out->root = sides_substituted(out, cond, cond->root, at, assign, assign->root)) < 0 ? -1 : 1;
}

/* An assignment chain whose value goes from link to link by copies (a leaf no foldable one, as a double constant:
   remove_sides 00457e30 395, is_foldable_leaf false): the front end gives the inner links their own actions, innermost
   first, each a plain copy of the link before (`x2 = x1`), and keeps the root's pair ASSIGN(a, ASSIGN(b, x)) in place
   (424-428: is_simple_address, no side effects left, opt_62: no result, nothing split) once the chain has four links
   or more; traced: the original compiler trace (the original ccm1q.exe, opt_5e's remove_sides dumps: four links
   give x1 = 0.0, x2 = x1, x4 = (x3 = x2); two and three links every link its own action).  The pair's code is the code
   of the two copies b = x, a = b (genblk emits the pair's statement label once, no byte of its own), so the bytes lose
   which runs were chains: only SDS debug records's records tell (CONVERT's event at the pair's statement starts a's and b's
   ranges together), lossy_rules.md's remove_sides entry.  Under the reading (inv_remove_sides_copy_chain_reading, the
   core's P12_COPY_CHAIN) a maximal run of four plain copies or more in one statement, each reading the variable the
   link before assigned, the first assigning a leaf with no side effects, is that chain; the runs found are counted
   either way (inv_remove_sides_copy_chains: the core's COPY_CHAINS row), each run's root pair (the last two links'
   variables, a's and b's: inv_remove_sides_copy_pairs, the core's COPY_PAIR rows, the debug check's correction names
   the reading where SDS debug records's first difference is one of them).  Switch remove_sides_copy_chain. */
int inv_remove_sides_copy_chain_reading, inv_remove_sides_copy_chains;
unsigned int inv_remove_sides_copy_pairs[INV_COPY_PAIRS][2];

/* (a plain assignment to a variable no temporary, ASSIGN(INDIRECT(VAR v), x): v, else 0; *right x.  O(1)) */
static int copy_target(const InvTree *t, int *right)
{
  const InvTreeNode *a, *x;
  if ( t->root < 0 || (a = &t->node[t->root])->opcode != OP_ASSIGN || a->left < 0 || a->right < 0 )
    return 0;
  x = &t->node[a->left];
  if ( x->opcode != OP_INDIRECT || x->left < 0 || t->node[x->left].opcode != OP_VARIABLE || sides_temporary(t->node[x->left].value) )
    return 0;
  *right = a->right;
  return t->node[x->left].value;
}

/* (tree j a link after tree i: a plain copy of the same kind in the same statement whose right side is INDIRECT(VAR v),
   v the variable tree i assigns.  O(1)) */
static int copy_follows(const InvTree *trees, const int *ids, int i, int j)
{
  const InvTreeNode *x;
  int v, w, right, r;
  if ( (ids && (ids[i] & INV_STATEMENT_PART) != (ids[j] & INV_STATEMENT_PART)) || !(v = copy_target(&trees[i], &r)) || !(w = copy_target(&trees[j], &right))
       || w == v || trees[i].node[trees[i].root].kind != trees[j].node[trees[j].root].kind )
    return 0;
  x = &trees[j].node[right];
  return x->opcode == OP_INDIRECT && x->left >= 0 && trees[j].node[x->left].opcode == OP_VARIABLE && trees[j].node[x->left].value == v;
}

/* (the run of copy links starting at tree k, k no link after the tree before it: its end (exclusive) when it holds four
   links or more, else -1.  O(run)) */
static int copy_links(const InvTree *trees, const int *ids, int k, int count)
{
  int j, right;
  if ( !copy_target(&trees[k], &right) || sides_effect(&trees[k], right) || (k > 0 && copy_follows(trees, ids, k - 1, k)) )
    return -1;
  for ( j = k + 1; j < count && copy_follows(trees, ids, j - 1, j); ++j )
    ;
  return j - k >= 4 ? j : -1;
}

/* (the run [k, end) nested as its chain: ASSIGN(left[end-1], ... ASSIGN(left[k], leaf)).  The root, -1 full.
   O(run x nodes)) */
static int copy_chain(InvTree *out, const InvTree *trees, int k, int end)
{
  const InvTreeNode *r = &trees[k].node[trees[k].root];
  int chain = inv_make_binary_folded_tree_copy_into(out, &trees[k], r->right), j, l;
  for ( j = k; j < end && chain >= 0; ++j )
  {
    r = &trees[j].node[trees[j].root];
    chain = (l = inv_make_binary_folded_tree_copy_into(out, &trees[j], r->left)) < 0 ? -1 : inv_inst_tree_add(out, OP_ASSIGN, r->kind, 0, l, chain);
  }
  return chain;
}

/* The statement's trees in order (ids moved with them): each remove_sides assignment (inv_remove_sides_value) goes into
   the first later tree reading its temporary, the assignment dropped; one no later tree reads is its call alone (the
   result unread: remove_sides assigned it all the same); a postfix split (postfix_split: t = v, v += c) into the first
   later reader of t as v, the effect a COMMA's tail; a local's constant assignment into the next tree reading it
   (nested_constant); an assignment chain's split links under its kept root pair (chain_links), a chain copied link
   to link under the reading (copy_links).  The trees' new count; a tree left reading a temporary is the caller's to refuse.  O(trees^2 x
   nodes) */
int inv_remove_sides_merge(InvTree *trees, int *ids, int count)
{
  static InvTree merged, commas;
  int k = 0, j, at, temporary;
  while ( k < count )
  {
    const InvTreeNode *a;
    int first;
    if ( !inv_rules_off("remove_sides_copy_chain") && (first = copy_links(trees, ids, k, count)) >= 0 )
    {
      /* (a chain copied link to link, under the reading: copy_links) */
      if ( inv_remove_sides_copy_chains < INV_COPY_PAIRS )
      {
        int right;
        inv_remove_sides_copy_pairs[inv_remove_sides_copy_chains][0] = (unsigned int)copy_target(&trees[first - 1], &right);
        inv_remove_sides_copy_pairs[inv_remove_sides_copy_chains][1] = (unsigned int)copy_target(&trees[first - 2], &right);
      }
      ++inv_remove_sides_copy_chains;
      merged.count = 0;
      if ( inv_remove_sides_copy_chain_reading && (merged.root = copy_chain(&merged, trees, k, first)) >= 0 )
      {
        trees[k] = merged;
        memmove(&trees[k + 1], &trees[first], sizeof(InvTree) * (unsigned int)(count - first));
        if ( ids )
          ids[k] = ids[first - 1], memmove(&ids[k + 1], &ids[first], sizeof(int) * (unsigned int)(count - first));
        count -= first - k - 1, ++k;
        continue;
      }
    }
    if ( !inv_rules_off("remove_sides_chain_links") && (first = chain_links(trees, ids, k)) >= 0 )
    {
      /* (an assignment chain's split links back under its kept root pair: chain_links) */
      merged.count = 0;
      if ( (merged.root = chain_nested(&merged, trees, first, k)) >= 0 )
      {
        trees[first] = merged;
        memmove(&trees[first + 1], &trees[k + 1], sizeof(InvTree) * (unsigned int)(count - k - 1));
        if ( ids )
          ids[first] = ids[k], memmove(&ids[first + 1], &ids[k + 1], sizeof(int) * (unsigned int)(count - k - 1));
        count -= k - first, k = first + 1;
        continue;
      }
    }
    if ( k + 1 < count && (!ids || (ids[k] & INV_STATEMENT_PART) == (ids[k + 1] & INV_STATEMENT_PART)) && !inv_rules_off("remove_sides_nested_constant")
         && (at = nested_constant(&trees[k], &trees[k + 1])) >= 0 )
    {
      /* (a local's constant assignment inside the next tree's expression: its read the assignment) */
      merged.count = 0;
      if ( (merged.root = sides_substituted(&merged, &trees[k + 1], trees[k + 1].root, at, &trees[k], trees[k].root)) >= 0 )
      {
        trees[k + 1] = merged;
        memmove(&trees[k], &trees[k + 1], sizeof(InvTree) * (unsigned int)(count - k - 1));
        if ( ids )
          memmove(&ids[k], &ids[k + 1], sizeof(int) * (unsigned int)(count - k - 1));
        --count;
        continue;
      }
    }
    if ( k + 2 < count && !inv_rules_off("remove_sides_postfix") && (temporary = postfix_split(&trees[k], &trees[k + 1])) )
    {
      /* a postfix value (`while (n--)`: t = n, n += -1, the test of t; traced: the original compiler trace
         analysis/phase12/traces/postdec-condition-v1.txt): its reader reads v, the effect a COMMA's tail after it (the
         printer's v-- at that read, as make_increment's pending effect prints) */
      int l, r;
      a = &trees[k].node[trees[k].root];
      for ( j = k + 2; j < count && (at = sides_read(&trees[j], trees[j].root, temporary)) < 0; ++j )
        ;
      merged.count = 0;
      if ( j < count && (l = sides_substituted(&merged, &trees[j], trees[j].root, at, &trees[k], a->right)) >= 0
           && (r = inv_make_binary_folded_tree_copy_into(&merged, &trees[k + 1], trees[k + 1].root)) >= 0
           && (merged.root = inv_inst_tree_add(&merged, OP_COMMA, merged.node[l].kind, 0, l, r)) >= 0 )
      {
        trees[j] = merged;
        memmove(&trees[k], &trees[k + 2], sizeof(InvTree) * (unsigned int)(count - k - 2));
        if ( ids )
          memmove(&ids[k], &ids[k + 2], sizeof(int) * (unsigned int)(count - k - 2));
        count -= 2;
        continue;
      }
    }
    if ( !inv_remove_sides_value(&trees[k]) && !inv_ccm_spill_all_temporaries_value(&trees[k]) )
    {
      ++k;
      continue;   /* (a spill's temporary (ccm_spill_all_temporaries 004211db) goes back to its reader alike) */
    }
    a = &trees[k].node[trees[k].root];
    temporary = trees[k].node[trees[k].node[a->left].left].value;
    for ( j = k + 1; j < count && (at = sides_read(&trees[j], trees[j].root, temporary)) < 0; ++j )
      ;
    if ( j < count && inv_ccm_spill_all_temporaries_value(&trees[k]) )
      inv_ccm_spill_all_temporaries_order(&trees[j], at);   /* (the spilled operand back on the left) */
    merged.count = 0;
    if ( j < count && comma_calls(&commas, trees, k, j, at) >= 0 && (at = sides_read(&commas, commas.root, temporary)) >= 0
         && (merged.root = sides_substituted(&merged, &commas, commas.root, at, &trees[k], a->right)) >= 0 )
    {
      /* (the calls between under the reader's COMMAs: they and the assignment out) */
      int gone = j - k;
      trees[j] = merged;
      memmove(&trees[k], &trees[j], sizeof(InvTree) * (unsigned int)(count - j));
      if ( ids )
        memmove(&ids[k], &ids[j], sizeof(int) * (unsigned int)(count - j));
      count -= gone;
      continue;
    }
    merged.count = 0;
    if ( j < count )
      merged.root = sides_substituted(&merged, &trees[j], trees[j].root, at, &trees[k], a->right);
    else
      merged.root = inv_make_binary_folded_tree_copy_into(&merged, &trees[k], a->right), j = k;
    if ( merged.root < 0 )
    {
      ++k;
      continue;
    }
    trees[j] = merged;
    if ( j == k )
      continue;
    memmove(&trees[k], &trees[k + 1], sizeof(InvTree) * (unsigned int)(count - k - 1));
    if ( ids )
      memmove(&ids[k], &ids[k + 1], sizeof(int) * (unsigned int)(count - k - 1));
    --count;
  }
  return count;
}

/* (the statement's tab lines from its end: the k-th (0 the last), 0 none.  O(lines)) */
static const char *tab_line_from_end(const InvOwnerInput *in, int s, int k)
{
  int q;
  for ( q = in->first[s + 1] - 1; q >= in->first[s]; --q )
    if ( in->line[q][0] == '\t' && !k-- )
      return in->line[q];
  return 0;
}
/* (the number of the statement's tab lines.  O(lines)) */
static int tab_lines(const InvOwnerInput *in, int s)
{
  int q, n = 0;
  for ( q = in->first[s]; q < in->first[s + 1]; ++q )
    n += in->line[q][0] == '\t';
  return n;
}
/* (a line `MOVE.z Dx,Dy`: its size and the two registers; `MOVE.z src,Dx`: the size and x (*from -1).  O(the line)) */
static int move_to_data(const char *line, char *size, int *from, int *to)
{
  char operands[INV_LINE];
  const char *comma;
  *from = -1;
  if ( !line || sscanf(line, "\tMOVE.%c\t%255[^\n]", size, operands) != 2 || !(comma = strrchr(operands, ',')) || comma[1] != 'D'
       || comma[2] < '0' || comma[2] > '7' || comma[3] )
    return 0;
  *to = comma[2] - '0';
  if ( comma - operands == 2 && operands[0] == 'D' && operands[1] >= '0' && operands[1] <= '7' )
    *from = operands[1] - '0';
  return 1;
}
/* (t's subtree at i copied into out, register reg's leaf replaced by with's subtree at at.  O(nodes)) */
static int graft_replacing(InvTree *out, const InvTree *t, int i, int reg, const InvTree *with, int at)
{
  const InvTreeNode *n;
  int l, r;
  if ( i < 0 )
    return -1;
  n = &t->node[i];
  if ( n->opcode == OP_REG && n->value == reg )
    return inv_inst_tree_graft(out, with, at);
  l = n->left >= 0 ? graft_replacing(out, t, n->left, reg, with, at) : -1;
  r = n->right >= 0 ? graft_replacing(out, t, n->right, reg, with, at) : -1;
  if ( (n->left >= 0 && l < 0) || (n->right >= 0 && r < 0) )
    return -1;
  return inv_inst_tree_add_like(out, n, l, r);
}
/* A condition's value an assignment whose value is a conditional expression, `if ((v = c ? a : b))`: remove_sides
   00457e30 at 366-391 gives each arm the assignment (make_assignment of the place to the arm converted, the
   conditional then the assignments' value), and bb_ebcc 00408da0 at 117-121 assigns the condition's value, effects and
   all, to a temporary it then tests: each arm `MOVE.z a,Dv` (the variable) and `MOVE.z Dv,Dt` (the temporary), the then
   arm's BRA to the join, whose `TST.z Dt` branches (traced: the original compiler trace
   analysis/phase12/traces/assigned-conditional-v1.txt; the recorded example's Count).  Found by the statements' lines:
   a statement b closing on a conditional branch to e = b + 2, falling into t = b + 1; t's lines a write of Dv, the copy
   `MOVE.z Dv,Dt` and a BRA to j = b + 3; e's the same write of another value and the same copy, falling into j; j's first
   line `TST.z Dt`, a conditional branch after it.  role[s]: 5 the test, 6 the then arm, 7 the else arm, 8 the join;
   test[s] its test, value[b] Dt.  The count found.  O(statements x lines) */
int inv_remove_sides_assigned_conditionals(const InvOwnerInput *in, const char (*labels)[64], int *role, int *test, int *value)
{
  int b, count = 0;
  for ( b = 0; b < in->statements; ++b )
    role[b] = 0, test[b] = -1, value[b] = -1;
  if ( inv_rules_off("remove_sides_assigned_conditional") )
    return 0;
  for ( b = 0; b + 3 < in->statements; ++b )
  {
    int t = b + 1, e = b + 2, j = b + 3, cc, v[2], d[2], f[2], from, to, a;
    char label[64], size[2], z;
    const char *bra, *tst = 0, *after = 0;
    if ( role[b] || !tab_line_from_end(in, b, 0) || !inv_lines_branch(tab_line_from_end(in, b, 0), &cc, label) || cc > 10
         || in->successors[2 * b] != t || in->successors[2 * b + 1] != e || !(bra = tab_line_from_end(in, t, 0))
         || !inv_lines_branch(bra, &cc, label) || cc != 11 || in->successors[2 * t + 1] != j || in->successors[2 * e] != j
         || tab_lines(in, t) != 3 || tab_lines(in, e) != 2 || strcmp(labels[j], label) )
      continue;
    for ( a = 0; a < 2; ++a )
    {
      int s = a ? e : t, k = a ? 0 : 1;
      if ( !move_to_data(tab_line_from_end(in, s, k), &size[a], &f[a], &d[a]) || f[a] < 0
           || !move_to_data(tab_line_from_end(in, s, k + 1), &z, &from, &to) || to != f[a] || z != size[a] )
        break;
      v[a] = f[a];
    }
    if ( a < 2 || v[0] != v[1] || d[0] != d[1] || d[0] == v[0] || size[0] != size[1] )
      continue;
    {
      int q, n = 0;
      char operand[16];
      for ( q = in->first[j]; q < in->first[j + 1] && n < 2; ++q )
        if ( in->line[q][0] == '\t' )
          *(n++ ? &after : &tst) = in->line[q];
      snprintf(operand, sizeof(operand), "\tTST.%c\tD%d", size[0], d[0]);
      if ( !tst || strncmp(tst, operand, strlen(operand)) || (tst[strlen(operand)] != '\n' && tst[strlen(operand)])
           || !after || !inv_lines_branch(after, &cc, label) || cc > 10 )
        continue;
    }
    role[b] = 5, role[t] = 6, role[e] = 7, role[j] = 8, test[b] = test[t] = test[e] = test[j] = b, value[b] = d[0], ++count;
  }
  return count;
}

/* The merge of such a condition (inv_remove_sides_assigned_conditionals): the test's condition C (the core prints
   `if (C) goto e`, C true the else arm's), the arms' assignments ASSIGN(v, a), ASSIGN(v, b) of one place, the join's
   condition over the temporary's register Dt: the join's condition with Dt's leaf the assignment
   ASSIGN(v, OP_CONDITIONAL(!C, COMMA(a, b))) (inv_crunch_conditional_merge's conditional: crunch branches to the else arm
   when the source's test fails).  1 when made.  O(the trees' nodes) */
int inv_remove_sides_assigned_conditional_merge(const InvTree *test, const InvTree *then_arm, const InvTree *else_arm, const InvTree *join, int reg,
                                                InvTree *out)
{
  static InvTree assignment;
  const InvTreeNode *p = then_arm->root >= 0 ? &then_arm->node[then_arm->root] : 0, *q = else_arm->root >= 0 ? &else_arm->node[else_arm->root] : 0;
  int c, a, b, v, pair, cond;
  if ( !p || !q || p->opcode != OP_ASSIGN || q->opcode != OP_ASSIGN || p->left < 0 || q->left < 0 || p->right < 0 || q->right < 0
       || test->root < 0 || join->root < 0 || !inv_inst_tree_equal(then_arm, p->left, else_arm, q->left) )
    return 0;
  assignment.count = 0;
  if ( (c = inv_inst_tree_graft(&assignment, test, test->root)) < 0 || (a = inv_inst_tree_graft(&assignment, then_arm, p->right)) < 0
       || (b = inv_inst_tree_graft(&assignment, else_arm, q->right)) < 0 || (v = inv_inst_tree_graft(&assignment, then_arm, p->left)) < 0 )
    return 0;
  if ( (c = inv_inst_tree_add(&assignment, OP_LNOT, 4, 1, c, -1)) < 0
       || (pair = inv_inst_tree_add(&assignment, OP_COMMA, assignment.node[a].kind, 0, a, b)) < 0
       || (cond = inv_inst_tree_add(&assignment, OP_CONDITIONAL, p->kind, 0, c, pair)) < 0
       || (assignment.root = inv_inst_tree_add_like(&assignment, p, v, cond)) < 0 )
    return 0;
  out->count = 0;
  return (out->root = graft_replacing(out, join, join->root, reg, &assignment, assignment.root)) >= 0;
}
