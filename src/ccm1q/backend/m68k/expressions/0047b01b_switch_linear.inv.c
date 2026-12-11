/* Inverse of switch_linear (0047b01b, the linear switch emitter), from its code: the selector
   ranged (switch_range: the shift), typed (copy_words8); each case of the case chunks
   compared (make_node 0x56 of the selector's copy and its value shifted, a typed constant)
   and branched on to its label (emit_conditional_branch, its case text on the stack); under
   opt_27 a case of the default label whose following cases all go there ends the chunk; the
   default jump (emit_jump_to_label, branch always) unless under opt_27 the switch falls into
   it (falls_into).  So the node journal and the trace give the course
   (inv_switch_linear_member: 1, 0, or -1 for a node the journal does not give). */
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

/* the selector's type (an enumeration converted to its integer kind in place, the unsigned
   flag set) copied onto the stack (copy_words8): its words */
static int selector_typed(SwState *s, unsigned int node, unsigned int *words)
{
  const InvDriverCall *c;
  InvNode *n;
  int status;
  KNOWN(n, node);
  if ( (n->type.kind_qualifiers & 0xf) == 9 )
  {
    unsigned int kind, copy, converted;
    TAKE(INV_DRIVER_ENUM_KIND, node);
    kind = c->value & 0xff;
    TAKE(INV_DRIVER_COPY_TREE, node);
    copy = c->value;
    TAKE(INV_DRIVER_CONVERT, copy);
    NEED((c->d & 0xffff) == kind);
    s->type_at = c->b, converted = c->value;
    TAKE(INV_DRIVER_COPY48, node);
    NEED(c->b == converted);
    KNOWN(n, converted);
    {
      InvNode m = *n;
      KNOWN(n, node);
      *n = m;
    }
  }
  KNOWN(n, node);
  n->type.kind_qualifiers |= 0x20;
  TAKE_ANY(INV_DRIVER_COPY8);
  NEED((!s->type_at || c->a == s->type_at) && c->b == node && c->c == ((const unsigned int *)n)[0] && c->d == ((const unsigned int *)n)[1]);
  s->type_at = c->a, words[0] = c->c, words[1] = c->d;
  return 1;
}

/* a copy of the selector compared (make_node) with a typed constant, branched on */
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
static int linear(SwState *s, const unsigned int *table, const unsigned int *action, const unsigned int *range)
{
  const InvDriverCall *c;
  const InvNode *n;
  const unsigned int *chunk;
  unsigned int node = action[12], type, shift, buffer = 0;
  int status;
  TAKE(INV_DRIVER_SWITCH_RANGE, action);
  NEED(c->b == (unsigned int)range);
  shift = c->value;
  KNOWN(n, node);
  TAKE_ANY(INV_DRIVER_COPY8);
  NEED(c->b == node && c->c == ((const unsigned int *)n)[0] && c->d == ((const unsigned int *)n)[1]);
  type = c->a;
  for ( chunk = (const unsigned int *)table[1]; chunk; chunk = (const unsigned int *)chunk[0] )
  {
    unsigned int j;
    for ( j = 0; chunk[1] > j; ++j )
    {
      unsigned int label = ((const unsigned int *)chunk[2 * j + 3])[3], value = chunk[2 * j + 2] >> shift, made;
      if ( opt_27_sw && ((const unsigned int *)action[10])[3] == label )
      {
        unsigned int from = j + 1, m;
        int rest = 1;
        const unsigned int *k;
        for ( k = chunk; rest && k; k = (const unsigned int *)k[0] )
        {
          for ( m = from; rest && k[1] > m; ++m )
            if ( k[2 * m + 3] != action[10] )
              rest = 0;
          from = 0;
        }
        if ( rest )
          break;
      }
      RUN(compared(s, node, 0x56, value, type, (unsigned int)int_type_header_sw, &made));
      TAKE(INV_DRIVER_EMIT_COND_BRANCH, made);
      NEED(c->b == label && (!buffer || c->c == buffer));
      buffer = c->c;
    }
  }
  {
    unsigned int falls = 0;
    if ( opt_27_sw )
    {
      TAKE(INV_DRIVER_FOLD_STEP, 0x40a454);
      NEED(c->b == (unsigned int)action && c->c == action[10]);
      falls = c->value;
    }
    if ( !falls )
    {
      TAKE(INV_DRIVER_EMIT_JUMP, (unsigned int)branch_always_sw);
      NEED(c->b == ((const unsigned int *)action[10])[3] && c->c == (unsigned int)default_text_sw);
    }
  }
  return 1;
}

int inv_switch_linear_member(const void *table, const void *action, const void *range, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                             int count, void *work, unsigned int work_size)
{
  SwState s;
  int status;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(SwNode)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : linear(&s, table, action, range);
  if ( status == 1 )
    status = s.k == count;
  tdestroy(s.root, kept);
  return status;
}

/* (qsort's order of case values) */
static int by_case_value(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}
/* The generating direction (the decompiler, Phase 12 task 12): switch_linear inverted at the code.  After switch_range,
   per case in the case list's order (the source's: case_table + 4's chunks) the selector against the case's value
   (make_node 0x56, 86) and the branch to its label (emit_conditional_branch 0045008c); at the end the default jump
   unless opt_27 and the switch falls into its default (emit_jump_to_label: the next statement's, see
   inv_emit_switch_generate).  Under opt_27 the cases from one going to the default's label on, when all the rest go
   there too, are left out: the case table has them, the code not (the original compiler trace the switch printed
   without them; their compares would be the same jumps to the default).  The cases in the compares' order into out,
   their count; -1 a compare of another opcode or a value twice.  O(n log n) time (the values distinct: a sorted copy,
   qsort), O(n) memory */
int inv_switch_linear_generate(const InvSwitchCompare *c, int n, InvSwitchGen *out)
{
  static int values[INV_SWITCH_CASES];
  int k;
  if ( n > INV_SWITCH_CASES - out->cases )
    return -1;
  for ( k = 0; k < n; ++k )
  {
    if ( c[k].opcode != 86 )
      return -1;
    values[k] = out->case_[out->cases].value = c[k].value;
    snprintf(out->case_[out->cases++].label, sizeof(out->case_[0].label), "%s", c[k].label);
  }
  qsort(values, (unsigned int)n, sizeof(int), by_case_value);
  for ( k = 1; k < n; ++k )
    if ( values[k] == values[k - 1] )
      return -1;
  return n;
}
