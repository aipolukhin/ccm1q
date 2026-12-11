/* Inverse of switch_direct (00477e54, the direct-table switch emitter), from its code: with
   cases, the narrower of the signed and unsigned spans, the selector prepared
   (switch_prepare: the shift), a table label (ccm_new_internal_name_id), the table's indexed
   jump (t_gdirect of the span), the label line in section 0 (select_section,
   put_internal_label_line, gensym); the entries in value order (signed: the entries at or
   after the low bound's first, then the earlier ones; each value sign-extended to the case
   width) with default entries filling the gaps (emit_default_entry, emit_case_entry); without
   cases the default jump unless the switch falls into it.  So the trace gives the course
   (inv_switch_direct_member: 1, 0, or -1 for a width out of the masks' range). */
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
extern int low_bit_masks_sw[34] __asm__("DAT_004b5550");
extern int sign_bit_masks_sw[34] __asm__("DAT_004b54c8");

/* the default entries up to a case value, then its entry */
static int entries(SwState *s, unsigned int directive, unsigned int *base, unsigned int default_label, int signed_values, unsigned int value, unsigned int *at,
                   unsigned int step, const unsigned int *pair)
{
  const InvDriverCall *c;
  int status;
  while ( signed_values ? (int)value > (int)*at : value > *at )
  {
    TAKE(INV_DRIVER_EMIT_DEFAULT, directive);
    NEED((!*base || c->b == *base) && c->c == default_label);
    *base = c->b, *at += step;
  }
  TAKE(INV_DRIVER_EMIT_CASE, directive);
  NEED((!*base || c->b == *base) && c->c == pair[1] && c->d == pair[0]);
  *base = c->b, *at += step;
  return 1;
}

static int direct(SwState *s, const unsigned int *table, const unsigned int *action, const unsigned int *range)
{
  const InvDriverCall *c;
  unsigned int default_label = ((const unsigned int *)action[10])[3];
  int status;
  if ( table[15] )
  {
    unsigned int span, shift, label, directive, step, base = 0;
    int signed_values;
    const unsigned int *chunk;
    if ( table[17] - table[16] < table[14] - table[13] )
      span = table[17] - table[16], signed_values = 1;
    else
      span = table[14] - table[13], signed_values = 0;
    TAKE(INV_DRIVER_SWITCH_PREPARE, action);
    NEED(c->d == (unsigned int)range);
    if ( (shift = c->value) )
      span >>= shift;
    TAKE(INV_DRIVER_NEW_NAME_ID, 0);
    label = c->value;
    TAKE(INV_DRIVER_T_GDIRECT, action[12]);
    NEED(c->b == label && c->c == span);
    directive = c->value;
    TAKE(INV_DRIVER_SELECT_SECTION, 0);
    TAKE(INV_DRIVER_LABEL_LINE, label);
    TAKE(INV_DRIVER_GENSYM, label);
    step = 1u << shift;
    if ( signed_values )
    {
      unsigned int at = table[16];
      int bits = (signed char)((const unsigned char *)table)[87], low, sign, pass;
      if ( bits < 0 || bits >= 34 )
        return -1;
      low = low_bit_masks_sw[bits], sign = sign_bit_masks_sw[bits];
      for ( pass = 0; pass < 2; ++pass )
      {
        int seen = 0;
        for ( chunk = (const unsigned int *)table[11]; chunk; chunk = (const unsigned int *)chunk[0] )
        {
          unsigned int k;
          for ( k = 0; chunk[1] > k; ++k )
          {
            const unsigned int *pair = &chunk[2 * k + 2];
            int value = low & (int)pair[0];
            if ( value & sign )
              value |= ~low;
            if ( (int)table[16] == value )
              seen = 1;
            if ( pass ? !seen : seen )
              RUN(entries(s, directive, &base, default_label, 1, (unsigned int)value, &at, step, pair));
          }
        }
      }
    }
    else
    {
      unsigned int at = table[13];
      for ( chunk = (const unsigned int *)table[11]; chunk; chunk = (const unsigned int *)chunk[0] )
      {
        unsigned int k;
        for ( k = 0; chunk[1] > k; ++k )
          RUN(entries(s, directive, &base, default_label, 0, chunk[2 * k + 2], &at, step, &chunk[2 * k + 2]));
      }
    }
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

int inv_switch_direct_member(const void *table, const void *action, const void *range, const InvNodeAt *journal, int journal_count, const InvDriverCall *calls,
                             int count, void *work, unsigned int work_size)
{
  SwState s;
  int status;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(SwNode)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : direct(&s, table, action, range);
  if ( status == 1 )
    status = s.k == count;
  tdestroy(s.root, kept);
  return status;
}

/* The generating direction (the decompiler, Phase 12 task 12): switch_direct inverted at the code, after the bound
   compare (switch_range: the selector above the high bound to the default): statement t (falling from the bound's)
   t_gdirect's widening of the index if any (inv_t_gdirect_generate) and emit_switch_jump's lines
   (inv_emit_switch_jump_generate: the table's label), then statement t + 1 labelled the table with an entry per value
   0..high (gen_tabentry: inv_gen_tabentry_generate), the default's label filling the values no case has
   (emit_default_entry).  The cases into out (value base + (k << shift) for entry k: switch_prepare's base subtracted
   before the bound, its t_gror's stride 1 << shift, the cursor's value_step), the statements read (2);
   0 when the code is no such table.  O(entries) time, O(1) memory besides out */
int inv_switch_direct_generate(const InvOwnerInput *in, const char (*labels)[64], int t, int high, int base, int shift, const char *selector,
                               const char *default_label, InvSwitchGen *out)
{
  char table[64], reg[16], label[64];
  int q, k, lines;
  if ( t + 1 >= in->statements || labels[t][0] || in->successors[2 * (t - 1)] != t )
    return 0;
  q = in->first[t], lines = in->first[t + 1] - q;
  if ( lines == 3 && inv_t_gdirect_generate(in->line[q], selector) )
    ++q, --lines;
  if ( lines != 2 || !inv_emit_switch_jump_generate(in->line[q], in->line[q + 1], table, reg) || strcmp(reg, selector) || strcmp(labels[t + 1], table)
       || in->first[t + 2] - in->first[t + 1] != high + 1 || high + 1 > INV_SWITCH_CASES - out->cases )
    return 0;
  for ( k = 0; k <= high; ++k )
  {
    if ( !inv_gen_tabentry_generate(in->line[in->first[t + 1] + k], table, label) )
      return out->cases = 0, 0;
    if ( strcmp(label, default_label) )
      out->case_[out->cases].value = (k << shift) + base, snprintf(out->case_[out->cases++].label, sizeof(out->case_[0].label), "%s", label);
  }
  return 2;
}
