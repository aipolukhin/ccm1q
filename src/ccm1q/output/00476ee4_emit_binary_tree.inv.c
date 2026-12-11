/* Inverse of emit_binary_tree (00476ee4), its level's choice from its code: over the cases
   [low, high] (values ascending, each with its label record) the middle case (the indexes'
   sum halved), the run of neighbours stepping by 1 << shift with the same record widened down
   and up; below it the bound one under the run's first value (shifted; 0 stays 0) kept at or
   above the low bound, above it one over its last value (all ones stays) kept at or under the
   high bound.  The records a level emits from that choice (the compares, branches, jumps,
   labels and the trees below and above) are parsed by switch_binary's member with its trace
   (inv_switch_binary_member); this gives the choice (inv_emit_binary_tree_run: always 1). */
#include "ccm1q_raw.h"
#include "inverse.h"

/* the bounds below and above a run (value_first .. value_last): one under its first value (0 stays 0) kept at or above
   the low bound, one over its last (all ones stays) kept at or under the high bound.  O(1) */
static void narrowed(InvBinaryRun *run, unsigned int low_bound, unsigned int high_bound)
{
  run->below_high = run->value_first ? run->value_first - 1 : 0;
  if ( run->below_high <= low_bound )
    run->below_high = low_bound;
  run->above_low = run->value_last != 0xffffffffu ? run->value_last + 1 : run->value_last;
  if ( high_bound <= run->above_low )
    run->above_low = high_bound;
}

/* the level's run from the middle case and its narrowed bounds (the code's choice).  O(the run's length) */
int inv_emit_binary_tree_run(const unsigned int *values, const unsigned int *records, unsigned int low, unsigned int high, unsigned int shift,
                             unsigned int low_bound, unsigned int high_bound, InvBinaryRun *run)
{
  unsigned int step = 1u << shift, first = (low + high) >> 1, last = first;
  while ( first > low && values[first] - values[first - 1] == step && records[first] == records[first - 1] )
    --first;
  while ( last < high && values[last + 1] - values[last] == step && records[last] == records[last + 1] )
    ++last;
  run->first = first, run->last = last, run->value_first = values[first] >> shift, run->value_last = values[last] >> shift;
  narrowed(run, low_bound, high_bound);
  return 1;
}

static int equal_code = -1;   /* (backend_lower_condition_selector(86)'s branch: BEQ's condition) */

/* the values first .. last to label as cases.  O(last - first) */
static int cases_to(InvSwitchGen *out, unsigned int first, unsigned int last, const char *label)
{
  unsigned int v;
  if ( last < first || last - first >= (unsigned int)(INV_SWITCH_CASES - out->cases) )
    return 0;
  for ( v = first;; ++v )
  {
    out->case_[out->cases].value = (int)v;
    snprintf(out->case_[out->cases++].label, sizeof(out->case_[0].label), "%s", label);
    if ( v == last )
      return 1;
  }
}

/* (the item at *k a statement's label of that name: taken.  O(1)) */
static int label_item(const InvSwitchCompare *c, int n, int *k, const char *label)
{
  if ( *k >= n || c[*k].opcode != -1 || strcmp(c[*k].label, label) )
    return 0;
  return ++*k, 1;
}

/* The generating direction (the decompiler, Phase 12 task 12): emit_binary_tree inverted at the code.  A level's
   items (inv_switch_binary_generate's reading of the lines: a compare and its branch, opcode 86..91 and the constant;
   a branch with no line before it, emit_jump_to_label of backend_lower_condition_selector(86)'s code, opcode 0 and its
   condition; the jump, 11; a statement's label, -1) from *k, the bounds and the default's label given, back to the
   level's run and its sides, each by the code's own branch (the run's first value f, last l; the bounds below and above
   narrowed as the code narrows them):
     the jump alone: the run covering the bounds (every value of them to its label);
     87 f to the default, then the jump: a single case, no side;
     86 f: a single case with one side, the above bound its value (the tree below follows) or the low bound its value
       (the tree above);
     89 f then the equal branch: to the default, a single case with the side below (its tree follows); else the side
       above its one value (the highest case, the above bound) and the tree below;
     88 f then the equal branch: to the default, a single case with the side above (its tree follows); else the lowest
       case when the below bound is the low one (the tree above), or a new label: the tree above, the label, the tree
       below;
     else a run: 88 f unless f is the low bound (to the default: no side below; the lowest case when the below bound is
       the low one; else a new label, the tree below after the run); then 90 l to the run's label (no side below, the
       tree above follows), or 89 l (to the default: no side above; the highest case when the above bound is the high
       one; else a new label, the tree above last) unless l is the high bound, and the jump to the run's label.
   The cases into out (each value of a run, its label).  1 when the items from *k are such a tree (*k past them), else
   0.  O(the items + the cases) time, O(the tree's depth) stack */
int inv_emit_binary_tree_generate(const InvSwitchCompare *c, int n, int *k, unsigned int low_bound, unsigned int high_bound, const char *def,
                                  InvSwitchGen *out)
{
  const InvSwitchCompare *a = *k < n ? &c[*k] : 0, *b = *k + 1 < n ? &c[*k + 1] : 0, *y;
  InvBinaryRun run;
  int below_label, above_label;
  char label[64];
  if ( inv_rules_off("switch_binary_tree") )
    return 0;
  if ( equal_code == -1 && !inv_lines_branch("\tBEQ\t_1\n", &equal_code, label) )
    equal_code = -2;
  if ( !a )
    return 0;
  if ( a->opcode == 11 )
    return ++*k, cases_to(out, low_bound, high_bound, a->label);   /* (the run covering the bounds) */
  if ( a->opcode < 86 || a->opcode > 90 )
    return 0;
  run.value_first = run.value_last = (unsigned int)a->value;
  narrowed(&run, low_bound, high_bound);
  if ( a->opcode == 87 )
  {
    /* (a single case, no side) */
    if ( strcmp(a->label, def) || !b || b->opcode != 11 )
      return 0;
    return *k += 2, cases_to(out, run.value_first, run.value_first, b->label);
  }
  if ( a->opcode == 86 )
  {
    /* (a single case, one side: its own compare) */
    ++*k;
    if ( run.above_low == high_bound && run.value_first == high_bound && run.value_first != low_bound )
      return cases_to(out, run.value_first, run.value_first, a->label) && inv_emit_binary_tree_generate(c, n, k, low_bound, run.below_high, def, out);
    if ( run.below_high == low_bound && run.value_first == low_bound && run.value_first != high_bound )
      return cases_to(out, run.value_first, run.value_first, a->label) && inv_emit_binary_tree_generate(c, n, k, run.above_low, high_bound, def, out);
    return 0;
  }
  if ( b && b->opcode == 0 && b->value == equal_code && (a->opcode == 88 || a->opcode == 89) )
  {
    /* (a single case: the compare, the equal branch to it) */
    *k += 2;
    if ( !cases_to(out, run.value_first, run.value_first, b->label) )
      return 0;
    if ( a->opcode == 89 )
    {
      if ( !strcmp(a->label, def) )
        return !(run.above_low == high_bound && run.value_first == high_bound) && inv_emit_binary_tree_generate(c, n, k, low_bound, run.below_high, def, out);
      return run.below_high != low_bound && run.above_low == high_bound && cases_to(out, high_bound, high_bound, a->label)
             && inv_emit_binary_tree_generate(c, n, k, low_bound, run.below_high, def, out);
    }
    if ( !strcmp(a->label, def) )
      return !(run.below_high == low_bound && run.value_first == low_bound) && inv_emit_binary_tree_generate(c, n, k, run.above_low, high_bound, def, out);
    if ( run.below_high == low_bound )
      return cases_to(out, low_bound, low_bound, a->label) && inv_emit_binary_tree_generate(c, n, k, run.above_low, high_bound, def, out);
    return run.above_low != high_bound && inv_emit_binary_tree_generate(c, n, k, run.above_low, high_bound, def, out) && label_item(c, n, k, a->label)
           && inv_emit_binary_tree_generate(c, n, k, low_bound, run.below_high, def, out);
  }
  /* a longer run: its side below's compare unless it starts at the low bound */
  below_label = 0;
  if ( a->opcode == 88 )
  {
    ++*k;
    if ( run.value_first == low_bound )
      return 0;
    if ( strcmp(a->label, def) )
    {
      if ( run.below_high == low_bound )
      {
        if ( !cases_to(out, low_bound, low_bound, a->label) )
          return 0;
      }
      else
        below_label = 1;   /* (a new label: the tree below after the run) */
    }
  }
  else
    run.value_first = low_bound;
  y = *k < n ? &c[*k] : 0;
  if ( !y )
    return 0;
  run.value_last = y->opcode == 89 || y->opcode == 90 ? (unsigned int)y->value : high_bound;
  if ( run.value_last <= run.value_first )
    return 0;
  narrowed(&run, low_bound, high_bound);
  if ( y->opcode == 90 )
  {
    /* (the side above's compare to the run itself: no side below) */
    ++*k;
    return !below_label && run.above_low != high_bound && cases_to(out, run.value_first, run.value_last, y->label)
           && inv_emit_binary_tree_generate(c, n, k, run.above_low, high_bound, def, out);
  }
  above_label = 0;
  if ( y->opcode == 89 )
  {
    ++*k;
    if ( strcmp(y->label, def) )
    {
      if ( run.above_low == high_bound )
      {
        if ( !cases_to(out, high_bound, high_bound, y->label) )
          return 0;
      }
      else if ( below_label )
        above_label = 1;   /* (a new label: the tree above last) */
      else
        return 0;          /* (no side below: the code's 90 to the run) */
    }
  }
  if ( *k >= n || c[*k].opcode != 11 || !cases_to(out, run.value_first, run.value_last, c[*k].label) )
    return 0;
  ++*k;
  if ( below_label && !(label_item(c, n, k, a->label) && inv_emit_binary_tree_generate(c, n, k, low_bound, run.below_high, def, out)) )
    return 0;
  return !above_label || (label_item(c, n, k, y->label) && inv_emit_binary_tree_generate(c, n, k, run.above_low, high_bound, def, out));
}
