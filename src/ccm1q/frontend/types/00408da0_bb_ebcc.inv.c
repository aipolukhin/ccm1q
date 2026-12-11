/* Inverse of bb_ebcc (00408da0), from its code and its own recursion (a direct call: its
   records inline), parsed once in the code's order over the condition's spine before the call
   (the wrapper's snapshot, sorted for bsearch) and the code's own writes: a COMMA (49, 50) has
   its head appended to the current block (append_expression), its pending effects (+0x10)
   moved after its tail's (ccm1q_construct_49_50 49) and its tail branched on; a conditional
   (96, 97; pending effects an internal error) its test, else and then values branched on in
   new blocks (bb_beg) joined by recorded jumps (ccm1q_record_existing, set_jump_target), the
   value the true jump; another condition has its effects split off (remove_sides, then
   eval_en when it changed) and hoisted (hoist_comma_effects into the current block; none an
   internal error); a constant (constant_condition) keeps its effects in the block and gives
   the block's jump when nonzero, else 0; otherwise its effects follow a temporary holding the
   condition (or a logical not's operand: make_temporary, copy_expression_tree,
   make_assignment 51, append_expression), the block ends in a test (+0x24 3) of the
   condition (+0x30) and is closed (+4 bit 8), the value the block.  The current block after
   each callee is its record's.  So the spine before and the trace give the value and the
   blocks' ends (the moved effects are the tail's, split off by its own remove_sides)
   (inv_bb_ebcc_member: 1, 0, or -1 for the internal errors and a node the snapshot does not
   give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int current_block_ebcc __asm__("DAT_004bd66c");

typedef struct { unsigned int pointer; InvNode node; } EbccNode;
typedef struct { unsigned int block, condition; } EbccEnd;
typedef struct
{
  const InvNodeBefore *before;
  int before_count;
  void *root;
  EbccNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int current;
  EbccEnd ends[256];
  int end_count;
  unsigned int lefts[256][2];   /* (a condition's operand replaced by its temporary) */
  int left_count;
} EbccState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const EbccNode *)a)->pointer, y = ((const EbccNode *)b)->pointer;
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

static InvNode *node_of(EbccState *s, unsigned int pointer)
{
  EbccNode key, **found;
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

static const InvDriverCall *take(EbccState *s, int kind, unsigned int a, int any)
{
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return 0;
  return &s->calls[s->k++];
}

static int appended(EbccState *s, unsigned int tree)
{
  const InvDriverCall *c = take(s, INV_DRIVER_APPEND_EXPRESSION, s->current, 0);
  if ( !c || c->b != tree )
    return 0;
  s->current = c->out;
  return 1;
}

static int begun(EbccState *s)
{
  const InvDriverCall *c = take(s, INV_DRIVER_BB_BEG, s->current, 0);
  if ( !c )
    return 0;
  s->current = c->value;
  return 1;
}

static int jumped(EbccState *s, unsigned int block, unsigned int target)
{
  const InvDriverCall *c = take(s, INV_DRIVER_JUMP_TARGET, block, 0);
  return c && c->b == target;
}

static int recorded(EbccState *s, unsigned int *value)
{
  const InvDriverCall *c = take(s, INV_DRIVER_RECORD_EXISTING, s->current, 0);
  if ( !c )
    return 0;
  *value = c->value;
  return 1;
}

/* the condition held in a temporary: its assignment and the effects appended */
static int held(EbccState *s, unsigned int value, unsigned int effects, unsigned int *temporary)
{
  const InvDriverCall *c, *type;
  unsigned int copy;
  if ( !(type = take(s, INV_DRIVER_COPY8, 0, 1)) || type->b != value || !(c = take(s, INV_DRIVER_MAKE_TEMPORARY, type->a, 0)) )
    return 0;
  *temporary = c->value;
  if ( !(c = take(s, INV_DRIVER_COPY_TREE, *temporary, 0)) )
    return 0;
  copy = c->value;
  if ( !(c = take(s, INV_DRIVER_MAKE_ASSIGNMENT, 51, 0)) || c->b != copy || c->c != value )
    return 0;
  return appended(s, c->value) && appended(s, effects);
}

static int branched(EbccState *s, unsigned int condition, unsigned int *value)
{
  const InvDriverCall *c;
  InvNode *n = node_of(s, condition);
  int opcode, got;
  if ( !n )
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
    return branched(s, tail, value);
  }
  if ( opcode == 96 || opcode == 97 )
  {
    unsigned int test_jump, else_jump, else_exit, true_block, true_jump, then_jump;
    if ( n->unknown_10 )
      return -1;   /* (bb_ebcc: unexpected side) */
    if ( (got = branched(s, n->left_1c, &test_jump)) != 1 )
      return got;
    if ( !begun(s) || (got = branched(s, node_of(s, condition)->third_24, &else_jump)) != 1 )
      return got == -1 ? -1 : 0;
    if ( !begun(s) || !recorded(s, &else_exit) || !begun(s) )
      return 0;
    true_block = s->current;
    if ( !recorded(s, &true_jump) || !begun(s) || !jumped(s, test_jump, s->current) )
      return 0;
    if ( (got = branched(s, node_of(s, condition)->right_20, &then_jump)) != 1 )
      return got;
    if ( !begun(s) || !jumped(s, else_jump, true_block) || !jumped(s, else_exit, s->current) || !jumped(s, then_jump, true_block) )
      return 0;
    return *value = true_jump, 1;
  }
  {
    unsigned int effects = 0, hoisted, hoisted_left;
    int hoisted_opcode;
    if ( !(c = take(s, INV_DRIVER_REMOVE_SIDES, condition, 0)) || c->c != 4 || c->d )
      return 0;
    effects = c->out;
    if ( c->value && !take(s, INV_DRIVER_EVAL_EN, condition, 0) )
      return 0;
    if ( !(c = take(s, INV_DRIVER_HOIST, (unsigned int)&current_block_ebcc, 0)) || c->b != condition || c->c != 4 )
      return 0;
    hoisted = c->value, hoisted_left = c->d, hoisted_opcode = (signed char)c->e, s->current = c->out;
    if ( !hoisted )
      return -1;   /* (bb_ebcc: ccm_template_error) */
    if ( !(c = take(s, INV_DRIVER_CONSTANT_CONDITION, hoisted, 0)) )
      return 0;
    if ( c->value )
    {
      int nonzero = (unsigned char)c->out;
      if ( effects && !appended(s, effects) )
        return 0;
      if ( !nonzero )
        return *value = 0, 1;
      return recorded(s, value) ? 1 : 0;
    }
    if ( effects )
    {
      unsigned int temporary;
      if ( hoisted_opcode == 18 )
      {
        if ( !held(s, hoisted_left, effects, &temporary) || s->left_count >= 256 )
          return 0;
        s->lefts[s->left_count][0] = hoisted, s->lefts[s->left_count++][1] = temporary;
      }
      else
      {
        if ( !held(s, hoisted, effects, &temporary) )
          return 0;
        hoisted = temporary;
      }
    }
    if ( s->end_count >= 256 )
      return 0;
    s->ends[s->end_count].block = s->current, s->ends[s->end_count++].condition = hoisted;
    return *value = s->current, 1;
  }
}

int inv_bb_ebcc_member(const void *condition, unsigned int value, const InvNodeBefore *before, int before_count, unsigned int current_before,
                       unsigned int current_after, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  static EbccState s;
  unsigned int got = 0;
  int result, j;
  s.before = before, s.before_count = before_count, s.root = 0, s.pool = work, s.pool_count = 0, s.pool_max = (int)(work_size / sizeof(EbccNode));
  s.calls = calls, s.count = count, s.k = 0, s.current = current_before, s.end_count = 0, s.left_count = 0;
  result = branched(&s, (unsigned int)condition, &got);
  if ( result == 1 )
  {
    result = s.k == count && got == value && s.current == current_after;
    for ( j = 0; result && j < s.end_count; ++j )   /* (the blocks' ends: a test of the condition, closed) */
    {
      const unsigned char *block = (const unsigned char *)s.ends[j].block;
      result = block[36] == 3 && *(const unsigned int *)(block + 48) == s.ends[j].condition && (block[4] & 8);
    }
    for ( j = 0; result && j < s.left_count; ++j )   /* (a logical not's operand replaced by its temporary) */
      result = ((const InvNode *)s.lefts[j][0])->left_1c == s.lefts[j][1];
  }
  tdestroy(s.root, kept);
  return result;
}

/* The generating direction: || and && in an if's condition.  statement 00411a57 branches over its then part on
   bb_ebcc(make_logical_not(c)); parse_operator 00440cf0 makes `a || b` make_conditional(a, 1, !!b) and `a && b`
   make_conditional(a, !!b, 0) (tokens 38 and 37, priorities 5 and 6), and bb_ebcc on a conditional (96, 97, above)
   branches on its test, then on its arms in new blocks joined by recorded jumps, a constant arm a recorded jump (1) or
   none (0).  After the jumps' threading each operand's test branches to the then part, to the join or to a later test,
   the last falling into the then part (traced: the original compiler trace analysis/phase12/traces/or-and-v1.txt:
   `k == 69 || k == 87` is BEQ then / BNE join, `(k == 1 || h == 2) && g == 3` BEQ to the third test).
   Back from the tests (successors[2 k + 1] the k-th's branch target, each falling into k + 1): two adjacent pieces
   x .. y and y + 1 .. z are one when both branch to one place (the second tested when the first does not: their branch
   conditions' `p || q`) or when the first branches to z + 1, past the second (the second tested when the first does
   not branch: `!p && q`), the piece branching where the second does; each piece reduced as soon as it can (a stack).
   The piece ending at `last`: its first test, *to its branch target.  The second falling into the exit (the last
   statement, successors -1): z + 1 the exit, -1 (a loop's `while (a && b)` ending the function, the first test's branch
   to the exit; traced: the original compiler trace analysis/phase12/traces/while-chain-exit-v1.txt `BEQ
   _10` the RTS; the recorded example; switch bb_ebcc_chain_exit).  O(tests) time and memory */
typedef struct { int first, last, target; } EbccPiece;
static int chain_merge(const int *successors, const EbccPiece *a, const EbccPiece *b)
{
  int past = successors[2 * b->last] < 0 && !inv_rules_off("bb_ebcc_chain_exit") ? -1 : b->last + 1;
  return a->target == b->target ? '|' : a->target == past ? '&' : 0;
}
/* (the reduction above on the tests' targets alone.  O(tests) time and memory) */
int inv_bb_ebcc_chain(const int *successors, int first, int last, int *to)
{
  EbccPiece *stack = malloc(sizeof(EbccPiece) * (unsigned int)(last - first + 1));
  int top = 0, k, start;
  if ( !stack || last < first )
    return free(stack), -1;
  for ( k = first; k <= last; ++k )
  {
    stack[top].first = stack[top].last = k, stack[top++].target = successors[2 * k + 1];
    while ( top > 1 && chain_merge(successors, &stack[top - 2], &stack[top - 1]) )
      stack[top - 2].last = stack[top - 1].last, stack[top - 2].target = stack[top - 1].target, --top;
  }
  start = stack[top - 1].first, *to = stack[top - 1].target;
  free(stack);
  return start;
}
/* (the last test k of first .. last at which the tests from first reduce to one piece branching to `to` (the reduction
   above in one pass), -1 none: a loop's || / && test's end, `while (a || b)` both back to the body, `while (a && b)` the
   first past the second (inv_statement_while_test_last).  O(tests) time and memory) */
int inv_bb_ebcc_chain_end(const int *successors, int first, int last, int to)
{
  EbccPiece *stack = malloc(sizeof(EbccPiece) * (unsigned int)(last - first + 1));
  int top = 0, k, end = -1;
  if ( !stack || last < first )
    return free(stack), -1;
  for ( k = first; k <= last; ++k )
  {
    stack[top].first = stack[top].last = k, stack[top++].target = successors[2 * k + 1];
    while ( top > 1 && chain_merge(successors, &stack[top - 2], &stack[top - 1]) )
      stack[top - 2].last = stack[top - 1].last, stack[top - 2].target = stack[top - 1].target, --top;
    if ( top == 1 && stack[0].target == to )
      end = k;
  }
  free(stack);
  return end;
}

/* (OR(x, y): make_conditional(x, 1, y); AND(x, y): make_conditional(x, y, 0), the conditional's arms a COMMA pair under its
   right (inv_inst_tree_build's).  The root, -1 when the tree is full.  O(nodes)) */
static int chain_node(InvTree *out, const InvTree *x, const InvTree *y, int or)
{
  int a, b, c, pair;
  out->count = 0;
  if ( (a = inv_inst_tree_graft(out, x, x->root)) < 0 || (b = inv_inst_tree_graft(out, y, y->root)) < 0
       || (c = inv_inst_tree_add(out, OP_CONST, 4, or, -1, -1)) < 0
       || (pair = or ? inv_inst_tree_add(out, OP_COMMA, 4, 0, c, b) : inv_inst_tree_add(out, OP_COMMA, 4, 0, b, c)) < 0 )
    return -1;
  return out->root = inv_inst_tree_add(out, OP_CONDITIONAL, 4, 0, a, pair);
}
/* the condition under which the tests first .. last (branch[k - first] the k-th's branch tree) fall into the then part:
   the reduction above on the trees, each piece's condition kept both ways, its branch condition E and its fall's F (a
   test's F its tree's negation, codexp's inv_codexp_condition_negation; `p || q`: E = E1 || E2, F = F1 && F2; `!p && q`:
   E = F1 && E2, F = E1 || F2).  1 when the tests reduce to one piece branching to *to; *taken (when given) its E, the
   condition under which they branch there (`if (a || b) goto L;`).  O(tests x nodes) */
int inv_bb_ebcc_chain_tree(const InvTree *const *branch, const int *successors, int first, int last, InvTree *fall, InvTree *taken)
{
  int n = last - first + 1, top = 0, k, op, made = 0;
  EbccPiece *stack = malloc(sizeof(EbccPiece) * (unsigned int)(n > 0 ? n : 1));
  InvTree *e = malloc(sizeof(InvTree) * (unsigned int)(n > 0 ? n : 1)), *f = malloc(sizeof(InvTree) * (unsigned int)(n > 0 ? n : 1));
  InvTree *x = malloc(sizeof(InvTree)), *y = malloc(sizeof(InvTree));
  if ( !stack || !e || !f || !x || !y || n < 1 )
    goto done;
  for ( k = first; k <= last; ++k )
  {
    const InvTree *b = branch[k - first];
    stack[top].first = stack[top].last = k, stack[top].target = successors[2 * k + 1];
    if ( b->root < 0 || (e[top].count = 0, (e[top].root = inv_inst_tree_graft(&e[top], b, b->root)) < 0)
         || !inv_codexp_condition_negation(b, &f[top]) )
      goto done;
    ++top;
    while ( top > 1 && (op = chain_merge(successors, &stack[top - 2], &stack[top - 1])) )
    {
      InvTree *e1 = &e[top - 2], *f1 = &f[top - 2], *e2 = &e[top - 1], *f2 = &f[top - 1];
      if ( op == '|' ? chain_node(x, e1, e2, 1) < 0 || chain_node(y, f1, f2, 0) < 0
                     : chain_node(x, f1, e2, 0) < 0 || chain_node(y, e1, f2, 1) < 0 )
        goto done;
      *e1 = *x, *f1 = *y;
      stack[top - 2].last = stack[top - 1].last, stack[top - 2].target = stack[top - 1].target, --top;
    }
  }
  if ( top == 1 )
  {
    *fall = f[0], made = 1;
    if ( taken )
      *taken = e[0];
  }
done:
  free(stack), free(e), free(f), free(x), free(y);
  return made;
}
