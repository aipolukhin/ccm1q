/* Inverse of switch_linears (00479adb, the sorted linear switch emitter), from its code: with
   cases, the selector ranged (switch_range: the shift) and typed (copy_words8); over the cases
   (the case chunks in order, values ascending) a run of neighbours stepping by 1 << shift to one
   label: a run of one or two cases compared one case at a time (make_node 86 of the selector's
   copy and the value shifted, or 87 to the default for the last case when the switch falls
   into its label: falls_into), a longer run as a range: a compare below its first value to the
   default (0x58) unless it follows the previous case, then a compare to its last value (90, or
   89 to the default for the last run when the switch falls into its label); each compare
   branched on (emit_conditional_branch) with its comment, the default's text and the comment
   on its own line when the target is the default; at the end the default jump (emit_jump_to_label,
   branch always) unless the last target was the default or, under opt_27, the switch falls into
   it; without cases the default jump unless it falls into it.  So the node journal and the
   trace give the course (inv_switch_linears_member: 1, 0, or -1 for a node the journal does
   not give or more cases than it reads). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int poll_break_counter_sw __asm__("DAT_004bedc0");
extern unsigned int register_masks_sw[24] __asm__("DAT_004bc490");
extern unsigned int int_type_header_sw[2] __asm__("DAT_004b4b68");
extern char default_text_sw[] __asm__("s_;_default_004ae2d8");
extern char opt_27_sw __asm__("DAT_004be667");
extern int branch_always_sw __asm__("DAT_004bc814");
typedef struct { unsigned int pointer; InvNode node; } SwNode;
typedef struct
{
  const InvNodeAt *journal;
  int journal_count, applied;
  void *root;
  SwNode *pool;
  int pool_count, pool_max;
  const InvDriverCall *calls;
  int count, k;
  unsigned int type_at, counter;
} SwState;

static int compare_pointer(const void *a, const void *b)
{
  unsigned int x = ((const SwNode *)a)->pointer, y = ((const SwNode *)b)->pointer;
  return (x > y) - (x < y);
}

static void kept(void *node)
{
  (void)node;
}

static int node_set(SwState *s, unsigned int pointer, const InvNode *node)
{
  SwNode **found;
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

static InvNode *node_of(SwState *s, unsigned int pointer)
{
  SwNode key, **found;
  key.pointer = pointer;
  return (found = tfind(&key, &s->root, compare_pointer)) ? &(*found)->node : 0;
}

/* the journal's words up to the trace position (the poll counter its pseudo-object) */
static int applied(SwState *s)
{
  for ( ; s->applied < s->journal_count && s->journal[s->applied].record <= s->k; ++s->applied )
    if ( s->journal[s->applied].pointer == (unsigned int)&poll_break_counter_sw )
      s->counter = s->journal[s->applied].node.left_1c;
    else if ( !node_set(s, s->journal[s->applied].pointer, &s->journal[s->applied].node) )
      return 0;
  return 1;
}

static const InvDriverCall *take(SwState *s, int kind, unsigned int a, int any, int *status)
{
  const InvDriverCall *c;
  if ( s->k >= s->count || s->calls[s->k].kind != kind || (!any && s->calls[s->k].a != a) )
    return *status = 0, (const InvDriverCall *)0;
  c = &s->calls[s->k++];
  if ( !applied(s) )
    return *status = -1, (const InvDriverCall *)0;
  return c;
}

#define TAKE(kind, a) do { if ( !(c = take(s, (kind), (unsigned int)(a), 0, &status)) ) return status; } while ( 0 )
#define TAKE_ANY(kind) do { if ( !(c = take(s, (kind), 0, 1, &status)) ) return status; } while ( 0 )
#define NEED(x) do { if ( !(x) ) return 0; } while ( 0 )
#define KNOWN(n, pointer) do { if ( !((n) = node_of(s, (unsigned int)(pointer))) ) return -1; } while ( 0 )
#define RUN(x) do { if ( (status = (x)) != 1 ) return status; } while ( 0 )

static int compared(SwState *s, unsigned int node, unsigned int opcode, unsigned int constant, unsigned int constant_type, unsigned int node_type,
                    unsigned int *made)
{
  const InvDriverCall *c;
  const InvNode *n, *m;
  unsigned int copy, value;
  int status;
  TAKE(INV_DRIVER_COPY_NODE, node);
  copy = c->value;
  KNOWN(n, node);
  KNOWN(m, copy);
  NEED(!memcmp(n, m, 0x18) && !memcmp((const char *)n + 0x1c, (const char *)m + 0x1c, sizeof(*n) - 0x1c));
  TAKE(INV_DRIVER_TYPED_CONSTANT, constant);
  NEED(c->b == constant_type);
  value = c->value;
  TAKE(INV_DRIVER_MAKE_NODE, opcode);
  NEED(c->b == copy && c->c == value && c->d == node_type);
  *made = c->value;
  return 1;
}

/* the compare's target: for the last case, falls_into of its label decides the default */
static int target_of(SwState *s, const unsigned int *action, unsigned int count, unsigned int i, const unsigned int *records, unsigned int default_label,
                     unsigned int falls_opcode, unsigned int opcode, unsigned int *chosen, unsigned int *target)
{
  const InvDriverCall *c;
  int status;
  if ( count - 1 == i )
  {
    TAKE(INV_DRIVER_FOLD_STEP, 0x40a454);
    NEED(c->b == (unsigned int)action && c->c == records[i]);
    if ( c->value )
      return *chosen = falls_opcode, *target = default_label, 1;
  }
  *chosen = opcode, *target = ((const unsigned int *)records[i])[3];
  return 1;
}

/* a compare branched on: the target, its text (the default's for the default, else the comment) */
static int branched(SwState *s, unsigned int made, unsigned int target, unsigned int default_label, unsigned int *comment)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_EMIT_COND_BRANCH, made);
  NEED(c->b == target);
  if ( target == default_label )
    NEED(c->c == (unsigned int)default_text_sw);
  else
  {
    NEED(!*comment || c->c == *comment);
    *comment = c->c;
  }
  return 1;
}

static int linears(SwState *s, const unsigned int *table, const unsigned int *action, const unsigned int *range)
{
  static unsigned int values[4096], records[4096];
  const InvDriverCall *c;
  unsigned int node = action[12], default_label = ((const unsigned int *)action[10])[3];
  int status;
  if ( table[15] )
  {
    unsigned int count = table[15], n = 0, k, shift, type, expected = 0, i, start, target = 0, comment = 0, made, opcode;
    const unsigned int *chunk;
    const InvNode *selector;
    for ( chunk = (const unsigned int *)table[11]; chunk && n < count; chunk = (const unsigned int *)chunk[0] )
      for ( k = 0; chunk[1] > k && n < count; ++k )
      {
        if ( n >= sizeof(values) / sizeof(*values) )
          return -1;
        values[n] = chunk[2 * k + 2], records[n] = chunk[2 * k + 3], ++n;
      }
    if ( n != count )
      return -1;
    TAKE(INV_DRIVER_SWITCH_RANGE, action);
    NEED(c->b == (unsigned int)range);
    shift = c->value;
    KNOWN(selector, node);
    TAKE_ANY(INV_DRIVER_COPY8);
    NEED(c->b == node && c->c == ((const unsigned int *)selector)[0] && c->d == ((const unsigned int *)selector)[1]);
    type = c->a;
    for ( i = 0; i < count; ++i )
    {
      start = i;
      while ( count - 1 > i && values[i + 1] - values[i] == 1u << shift && records[i] == records[i + 1] )
        ++i;
      if ( i - start + 1 <= 2 )
      {
        unsigned int value;
        i = start;
        value = values[i] >> shift;
        RUN(target_of(s, action, count, i, records, default_label, 87, 86, &opcode, &target));
        RUN(compared(s, node, opcode, value, type, (unsigned int)int_type_header_sw, &made));
        RUN(branched(s, made, target, default_label, &comment));
        if ( expected == value )
          ++expected;
      }
      else
      {
        unsigned int first = values[start] >> shift, last = values[i] >> shift;
        if ( expected != first )
        {
          RUN(compared(s, node, 0x58, first, type, (unsigned int)int_type_header_sw, &made));
          RUN(branched(s, made, default_label, default_label, &comment));
        }
        RUN(target_of(s, action, count, i, records, default_label, 89, 90, &opcode, &target));
        RUN(compared(s, node, opcode, last, type, (unsigned int)int_type_header_sw, &made));
        RUN(branched(s, made, target, default_label, &comment));
        expected = last + 1;
      }
    }
    if ( target == default_label )
      return 1;
    if ( opt_27_sw )
    {
      TAKE(INV_DRIVER_FOLD_STEP, 0x40a454);
      NEED(c->b == (unsigned int)action && c->c == action[10]);
      if ( c->value )
        return 1;
    }
    TAKE(INV_DRIVER_EMIT_JUMP, (unsigned int)branch_always_sw);
    NEED(c->b == default_label && c->c == (unsigned int)default_text_sw);
    return 1;
  }
  TAKE(INV_DRIVER_FOLD_STEP, 0x40a454);
  NEED(c->b == (unsigned int)action && c->c == action[10]);
  if ( !c->value )
  {
    TAKE(INV_DRIVER_EMIT_JUMP, (unsigned int)branch_always_sw);
    NEED(c->b == default_label && c->c == (unsigned int)default_text_sw);
  }
  return 1;
}

int inv_switch_linears_member(const void *table, const void *action, const void *range, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                              int count, void *work, unsigned int work_size)
{
  SwState s;
  int status;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(SwNode)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : linears(&s, table, action, range);
  if ( status == 1 )
    status = s.k == count;
  tdestroy(s.root, kept);
  return status;
}

/* The generating direction (the decompiler, Phase 12 task 12): switch_linears inverted at the code.  Its compares in
   their order (inv_emit_switch_generate reads them off the lines: emit_conditional_branch 0045008c of make_node(opcode,
   the selector's copy, make_typed_constant(value))), with value_shift 0 (switch_range's rotation, t_gror, prints a line
   of its own):
     over the sorted cases (make_chunk_iterator .. next_chunk_iterator) a run of consecutive values to one target record
     (the inner loop: chunk_entry_first's step 1 << shift, chunk_entry_second's record equal) is
       of one or two cases: each compared, 86 (BEQ) to its label, or 87 (BNE) to the default label when it is the last
         case and falls_into 0040a454 says its record is where the switch falls;
       longer: 88 (BLO) of its first value to the default unless it follows the case before (next_expected), then 90
         (BLS) of its last value to its label, or 89 (BHI) to the default for the last run when it falls;
     at the end the default jump (emit_jump_to_label) unless the last went to the default or (opt_27) the switch falls
     into it: that jump is the next statement's (inv_emit_switch_generate leaves it).
   So the values ascend, an 87 / 89 comes last, a long run stands for its whole range, and the runs the cases form again
   (consecutive values, one label) are the compares' own: a single compare a run of at most two, a range one of three
   or more.  The cases into out (ascending; "" a case going where the switch falls), the default's label from 87 / 89
   / 88 (all one label: the default's, *(switch_action[10] + 12)).  The cases' count, -1 when the compares are no such
   sequence.  O(n + the runs' values) time, O(the cases) memory (out) */
int inv_switch_linears_generate(const InvSwitchCompare *c, int n, InvSwitchGen *out)
{
  static int run_of[INV_SWITCH_CASES];   /* (a case's compare: the range's index, -1 a single) */
  int k, v, next_expected = 0, low = 0, has_low = 0, first = out->cases;
  for ( k = 0; k < n; ++k )
  {
    const char *to = c[k].opcode == 86 || c[k].opcode == 90 ? c[k].label : "";
    int from = c[k].opcode == 88 || c[k].opcode == 89 || c[k].opcode == 90 ? (has_low ? low : next_expected) : c[k].value;
    if ( c[k].opcode < 86 || c[k].opcode > 90 || (c[k].opcode != 88 && has_low && c[k].opcode < 89) )
      return -1;
    if ( (c[k].opcode == 87 || c[k].opcode == 89) && k != n - 1 )
      return -1;   /* (only the last case or run goes where the switch falls) */
    if ( c[k].opcode != 86 && c[k].opcode != 90 )
    {
      /* (to the default: one label) */
      if ( out->default_label[0] && strcmp(out->default_label, c[k].label) )
        return -1;
      snprintf(out->default_label, sizeof(out->default_label), "%s", c[k].label);
    }
    if ( c[k].opcode == 88 )
    {
      if ( has_low )
        return -1;
      low = c[k].value, has_low = 1;
      continue;
    }
    if ( c[k].opcode >= 89 && c[k].value - from < 2 )
      return -1;   /* (a range has three values at least) */
    if ( out->cases > first && from <= out->case_[out->cases - 1].value )
      return -1;   /* (the values ascend) */
    for ( v = from; v <= c[k].value; ++v )
    {
      if ( out->cases >= INV_SWITCH_CASES )
        return -1;
      out->case_[out->cases].value = v, run_of[out->cases] = c[k].opcode >= 89 ? k : -1;
      snprintf(out->case_[out->cases++].label, sizeof(out->case_[0].label), "%s", to);
    }
    next_expected = c[k].opcode >= 89 ? c[k].value + 1 : next_expected + (next_expected == c[k].value);
    has_low = 0;
  }
  if ( has_low )
    return -1;
  /* the runs again: a maximal run of consecutive values to one label, its cases from one compare kind */
  for ( k = first; k < out->cases; k = v )
  {
    for ( v = k + 1; v < out->cases && out->case_[v].value == out->case_[v - 1].value + 1 && !strcmp(out->case_[v].label, out->case_[k].label); ++v )
      ;
    if ( v - k > 2 ? run_of[k] < 0 || run_of[v - 1] != run_of[k] || (k > first && run_of[k - 1] == run_of[k])
                   : run_of[k] >= 0 || run_of[v - 1] >= 0 )
      return -1;
  }
  return out->cases - first;
}
