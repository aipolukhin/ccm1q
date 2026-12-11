/* Inverse of switch_binary (00476dd8) and its tree emit_binary_tree (00476ee4), from their
   code: the selector ranged (switch_range: the shift); without cases the default jump unless
   the block falls into it (falls_into); with cases the tree over the case list (the case
   chunks in order, values ascending) from the first case to the last, bounds 0 and -1.  A tree
   over [low, high]: from the middle case the run of neighbours stepping by 1 << shift to one
   label widened both ways; a run covering the bounds the jump to its label (branch always);
   else the selector's copy compared (0x58) with the run's first value (shifted), the bounds
   below and above the run narrowed (one past it, kept within the given ones); a run of one
   case: neither side left the compare 87 to the default and the jump to the case; only the
   side below: the case's own compare (86) when the above bound is its value, else 89 to the
   default and the jump to the case by the class's code (backend_type_class, the code the
   jump's), then the tree below; only the side above: the same with 86 or the compare to the
   default, then the tree above; both: the compare to the lowest case, to the highest (89, the
   above side done) or to a new label (ccm_new_internal_name_id), the jump to the case, the tree
   above unless done, then (the below bound not the given one) the new label's line
   (put_internal_label_line) and the tree below.  A longer run: the side below to the lowest
   case or a new label, compared unless the run's first word is the low bound; a second compare
   (0x59) with the run's last value; the side above to the highest case, a new label, or (no
   side below) the run's own label with 90; compared unless the run's last word is the high
   bound; the jump to the run's label unless the 90 branch took it; then the label lines and
   the trees below and above.  Comments: the default's text, or the frame's buffer (one per
   tree level).  So the node journal and the trace give the course (inv_switch_binary_member:
   1, 0, or -1 for a node the journal does not give or more cases than it reads). */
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


typedef struct { const unsigned int *values, *records; unsigned int node, default_label, type, shift; } BinaryCases;

/* a comment in this tree level's buffer (fixed at its first use; not the default's text) */
static int comment_at(unsigned int pointer, unsigned int *frame)
{
  if ( pointer == (unsigned int)default_text_sw )
    return 0;
  if ( !*frame )
    *frame = pointer;
  return pointer == *frame;
}

/* the selector's copy compared with a value: COPY_NODE, the type copied (only the first time),
   the constant, the node */
static int compare_made(SwState *s, BinaryCases *b, unsigned int opcode, unsigned int value, int copy_type, unsigned int *made)
{
  const InvDriverCall *c;
  unsigned int copy;
  int status;
  TAKE(INV_DRIVER_COPY_NODE, b->node);
  copy = c->value;
  if ( copy_type )
  {
    TAKE_ANY(INV_DRIVER_COPY8);
    NEED(c->b == copy);
    b->type = c->a;
  }
  TAKE(INV_DRIVER_TYPED_CONSTANT, value);
  NEED(c->b == b->type);
  value = c->value;
  TAKE(INV_DRIVER_MAKE_NODE, opcode);
  NEED(c->b == copy && c->c == value && c->d == (unsigned int)int_type_header_sw);
  *made = c->value;
  return 1;
}

/* a branch on a node of the opcode (its byte at the call, the record's d: the branch lowers the
   node after) to a target with a comment */
static int cond_branch(SwState *s, unsigned int made, unsigned int opcode, unsigned int target, int default_text, unsigned int *frame)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_EMIT_COND_BRANCH, made);
  NEED(c->d == opcode && c->b == target && (default_text ? c->c == (unsigned int)default_text_sw : comment_at(c->c, frame)));
  return 1;
}

/* the jump to a case by the class's code (backend_type_class of the selector's type) */
static int class_jump(SwState *s, BinaryCases *b, unsigned int label, unsigned int *frame)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_TYPE_CLASS, b->type);
  TAKE_ANY(INV_DRIVER_EMIT_JUMP);   /* (the code backend_lower_condition_selector gives for 86 and the class) */
  NEED(c->b == label && comment_at(c->c, frame));
  return 1;
}

static int fresh_label(SwState *s, unsigned int *label)
{
  const InvDriverCall *c;
  int status;
  TAKE_ANY(INV_DRIVER_NEW_NAME_ID);
  *label = c->value;
  return 1;
}

static int label_line(SwState *s, unsigned int label)
{
  const InvDriverCall *c;
  int status;
  TAKE(INV_DRIVER_LABEL_LINE, label);
  return 1;
}

#define LABEL(i) (((const unsigned int *)b->records[i])[3])

static int tree(SwState *s, BinaryCases *b, unsigned int low, unsigned int high, unsigned int low_bound, unsigned int high_bound)
{
  const InvDriverCall *c;
  InvBinaryRun run;
  unsigned int first, last, frame = 0, node, node2, value_first, value_last, below_high, above_low, below_label, above_label;
  int status, has_below, above_kind;
  inv_emit_binary_tree_run(b->values, b->records, low, high, b->shift, low_bound, high_bound, &run);   /* (the level's choice: emit_binary_tree's inverse) */
  first = run.first, last = run.last, value_first = run.value_first, value_last = run.value_last, below_high = run.below_high, above_low = run.above_low;
  has_below = first != low, above_kind = last == high ? 0 : 2;
  if ( value_first == low_bound && value_last == high_bound )
  {
    TAKE(INV_DRIVER_EMIT_JUMP, (unsigned int)branch_always_sw);
    NEED(c->b == LABEL(first) && comment_at(c->c, &frame));
    return 1;
  }
  RUN(compare_made(s, b, 0x58, value_first, 1, &node));
  if ( first == last )   /* (a run of one case) */
  {
    switch ( above_kind + has_below )
    {
      case 0:
        RUN(cond_branch(s, node, 87, b->default_label, 1, &frame));
        TAKE(INV_DRIVER_EMIT_JUMP, (unsigned int)branch_always_sw);
        NEED(c->b == LABEL(first) && comment_at(c->c, &frame));
        return 1;
      case 1:
        if ( high_bound == above_low && value_first == above_low )
          RUN(cond_branch(s, node, 86, LABEL(first), 0, &frame));
        else
        {
          RUN(cond_branch(s, node, 89, b->default_label, 1, &frame));
          RUN(class_jump(s, b, LABEL(first), &frame));
        }
        return tree(s, b, low, first - 1, low_bound, below_high);
      case 2:
        if ( below_high == low_bound && value_first == low_bound )
          RUN(cond_branch(s, node, 86, LABEL(first), 0, &frame));
        else
        {
          RUN(cond_branch(s, node, 0x58, b->default_label, 1, &frame));
          RUN(class_jump(s, b, LABEL(first), &frame));
        }
        return tree(s, b, last + 1, high, above_low, high_bound);
      default:
        {
          int above_done = 0;
          below_label = b->default_label;
          if ( below_high == low_bound )
            RUN(cond_branch(s, node, 0x58, LABEL(low), 0, &frame));
          else if ( high_bound == above_low )
          {
            RUN(cond_branch(s, node, 89, LABEL(high), 0, &frame));
            above_done = 1;
          }
          else
          {
            RUN(fresh_label(s, &below_label));
            RUN(cond_branch(s, node, 0x58, below_label, 0, &frame));
          }
          RUN(class_jump(s, b, LABEL(first), &frame));
          if ( !above_done )
            RUN(tree(s, b, last + 1, high, above_low, high_bound));
          if ( below_high != low_bound )
          {
            if ( !above_done )
              RUN(label_line(s, below_label));
            RUN(tree(s, b, low, first - 1, low_bound, below_high));
          }
          return 1;
        }
    }
  }
  below_label = above_label = b->default_label;   /* (a longer run) */
  if ( has_below )
  {
    if ( below_high == low_bound )
      below_label = LABEL(low), has_below = 0;
    else
      RUN(fresh_label(s, &below_label));
  }
  if ( b->values[first] != low_bound )   /* (the code compares the unshifted word with the bound) */
    RUN(cond_branch(s, node, 0x58, below_label, 0, &frame));
  RUN(compare_made(s, b, 0x59, value_last, 0, &node2));
  if ( above_kind )
  {
    if ( high_bound == above_low )
      above_label = LABEL(high), above_kind = 0;
    else if ( has_below )
      RUN(fresh_label(s, &above_label));
    else
      above_label = LABEL(first), above_kind = -above_kind;
  }
  if ( b->values[last] != high_bound )
    RUN(cond_branch(s, node2, above_kind < 0 ? 90 : 0x59, above_label, 0, &frame));
  if ( above_kind >= 0 )
  {
    TAKE(INV_DRIVER_EMIT_JUMP, (unsigned int)branch_always_sw);
    NEED(c->b == LABEL(first) && comment_at(c->c, &frame));
  }
  if ( has_below )
  {
    RUN(label_line(s, below_label));
    RUN(tree(s, b, low, first - 1, low_bound, below_high));
  }
  if ( above_kind )
  {
    if ( above_kind > 0 )
      RUN(label_line(s, above_label));
    return tree(s, b, last + 1, high, above_low, high_bound);
  }
  return 1;
}

static int binary(SwState *s, const unsigned int *table, const unsigned int *action, const unsigned int *range)
{
  static unsigned int values[4096], records[4096];
  const InvDriverCall *c;
  BinaryCases b;
  int status;
  TAKE(INV_DRIVER_SWITCH_RANGE, action);
  NEED(c->b == (unsigned int)range);
  b.shift = c->value, b.node = action[12], b.default_label = ((const unsigned int *)action[10])[3], b.type = 0, b.values = values, b.records = records;
  if ( table[15] )
  {
    unsigned int count = table[15], n = 0, k;
    const unsigned int *chunk;
    for ( chunk = (const unsigned int *)table[11]; chunk && n < count; chunk = (const unsigned int *)chunk[0] )
      for ( k = 0; chunk[1] > k && n < count; ++k )
      {
        if ( n >= sizeof(values) / sizeof(*values) )
          return -1;
        values[n] = chunk[2 * k + 2], records[n] = chunk[2 * k + 3], ++n;
      }
    if ( n != count )
      return -1;
    return tree(s, &b, 0, count - 1, 0, 0xffffffffu);
  }
  TAKE(INV_DRIVER_FOLD_STEP, 0x40a454);
  NEED(c->b == (unsigned int)action && c->c == action[10]);
  if ( !c->value )
  {
    TAKE(INV_DRIVER_EMIT_JUMP, (unsigned int)branch_always_sw);
    NEED(c->b == b.default_label && c->c == (unsigned int)default_text_sw);
  }
  return 1;
}

int inv_switch_binary_member(const void *table, const void *action, const void *range, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                             int count, void *work, unsigned int work_size)
{
  SwState s;
  int status;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(SwNode)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : binary(&s, table, action, range);
  if ( status == 1 )
    status = s.k == count;
  tdestroy(s.root, kept);
  return status;
}

/* (tsearch's order of the labels tried) */
static int by_label(const void *a, const void *b)
{
  return strcmp((const char *)a, (const char *)b);
}
static void no_free(void *node)
{
  (void)node;
}

/* The generating direction (the decompiler, Phase 12 task 12): switch_binary inverted at the code.  Its items (the
   compares, branches, jumps and labels inv_emit_switch_generate reads after the selector) are emit_binary_tree's over
   the whole case list, bounds 0 and all ones (inv_emit_binary_tree_generate), its shift 0 (switch_range's rotation prints
   a line of its own).  The default's label is lost in the code: switch_binary takes it from the switch record
   (*(switch_node[10] + 12)) and the tree only branches to it, as it branches to the cases (87 / 88 / 89 to either); so
   each label a 87, 88 or 89 compare names, in the items' order, is tried as the default until a tree reads (the tree
   from it decides every branch).  The items the tree takes (its cases and the default's label in out), 0 none.
   O(the items' labels x the items) time, O(the cases + the labels) memory */
int inv_switch_binary_generate(const InvSwitchCompare *items, int n, InvSwitchGen *out)
{
  void *tried = 0;
  int d, k, first = out->cases, found = 0;
  if ( inv_rules_off("switch_binary_tree") )
    return 0;
  for ( d = 0; d < n && !found; ++d )
  {
    if ( items[d].opcode < 87 || items[d].opcode > 89 || tfind(items[d].label, &tried, by_label) )
      continue;
    tsearch(items[d].label, &tried, by_label);   /* (that label tried) */
    out->cases = first, k = 0;
    if ( inv_emit_binary_tree_generate(items, n, &k, 0, 0xffffffffu, items[d].label, out) )
      snprintf(out->default_label, sizeof(out->default_label), "%s", items[d].label), found = k;
  }
  tdestroy(tried, no_free);
  if ( !found )
    out->cases = first;
  return found;
}
