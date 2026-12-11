/* Inverse of emit_switch (004784a2), from its code: the selector's type saved
   (copy_words8, backend_type_class), the selector coded into the switch rules' register
   (switch_rules, codexp), its type set on the switch record; under opt_32 without opt_34 the
   statement label line; unless opt_1c the register taken, the case table built
   (build_case_table), its three trailing-zero counts (trailing_zeros), the counter polled
   (poll_break unless it wraps to 0), each of the five strategies scored through the table
   (its score function: the space, time and extra words; a strategy the flags exclude -1,
   -1) and its total (space times time plus one, or -1); the smallest, the fastest and the
   best chosen (opt_25 the smallest), a forced strategy taken when it scored; the chosen
   strategy's emitter called (switch_linear, switch_direct, switch_sdirect, switch_linears,
   switch_binary); the
   register released (invalidate_dependency_mask).  So the node journal, the strategy table
   after and the trace give the course (inv_emit_switch_member: 1, 0, or -1 for the score
   dump, the forced error and a node the journal does not give). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int poll_break_counter_sw __asm__("DAT_004bedc0");
extern unsigned int register_masks_sw[24] __asm__("DAT_004bc490");
extern unsigned int int_type_header_sw[2] __asm__("DAT_004b4b68");
extern char default_text_sw[] __asm__("s_;_default_004ae2d8");
extern char opt_27_sw __asm__("DAT_004be667");
extern int branch_always_sw __asm__("DAT_004bc814");
extern const char *register_names_es[] __asm__("PTR_DAT_004abf78");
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
extern char opt_32_sw __asm__("DAT_004be672");
extern char opt_34_sw __asm__("DAT_004be674");
extern char opt_1c_sw __asm__("DAT_004be65c");
extern char opt_39_sw __asm__("DAT_004be679");
extern char opt_3a_sw __asm__("DAT_004be67a");
extern char opt_25_sw __asm__("DAT_004be665");
extern unsigned int strategies_sw[60] __asm__("PTR_s_linearu_004ae1e8");
extern void __cdecl switch_linear_sw(void) __asm__("FUN_0047b01b");
extern void __cdecl switch_direct_sw(void) __asm__("FUN_00477e54");
extern void __cdecl switch_sdirect_sw(void) __asm__("FUN_00479009");
extern void __cdecl switch_linears_sw(void) __asm__("FUN_00479adb");
extern void __cdecl switch_binary_sw(void) __asm__("FUN_00476dd8");

static int emitted(SwState *s, const unsigned int *table, const unsigned int *action, unsigned int *taken)
{
  const InvDriverCall *c;
  const InvNode *n;
  unsigned int node = action[12], type, saved[2], rules, mask, i, j;
  unsigned int best_space = 0xffffffffu, best_total = 0xffffffffu, smallest = 0, fastest = 0, best = 0, chosen;
  int best_time = -1, status;
  KNOWN(n, node);
  TAKE_ANY(INV_DRIVER_COPY8);
  NEED(c->b == node && c->c == ((const unsigned int *)n)[0] && c->d == ((const unsigned int *)n)[1]);
  type = c->a, saved[0] = c->c, saved[1] = c->d;
  TAKE(INV_DRIVER_TYPE_CLASS, type);
  TAKE(INV_DRIVER_SWITCH_RULES, 0);
  rules = c->value;
  TAKE(INV_DRIVER_CODEXP, rules);
  NEED(c->b == node);
  TAKE(INV_DRIVER_COPY8, table[0] + 24);
  NEED(c->b == type && c->c == saved[0] && c->d == saved[1]);
  if ( opt_32_sw && !opt_34_sw )
  {
    TAKE(INV_DRIVER_SELECT_SECTION, 0);
    TAKE(INV_DRIVER_PUT_STMT_LABEL, ((const unsigned int *)table[0])[3]);
  }
  if ( opt_1c_sw )
    return 1;
  KNOWN(n, node);
  if ( n->left_1c >= 24 )
    return -1;
  mask = register_masks_sw[n->left_1c];
  *taken |= mask;
  TAKE(INV_DRIVER_BUILD_CASE_TABLE, action);
  NEED(c->b == (unsigned int)table);
  {
    static const unsigned int words[3] = {8, 18, 19}, bytes[3] = {40, 80, 81};
    for ( i = 0; i < 3; ++i )
    {
      TAKE(INV_DRIVER_TRAILING_ZEROS, table[words[i]]);
      NEED(((const unsigned char *)table)[bytes[i]] == (c->value & 0xff));
    }
  }
  if ( ++s->counter )
    TAKE(INV_DRIVER_FOLD_STEP, 0x48e538);   /* (poll_break) */
  for ( i = 0; i < 5; ++i )
  {
    const unsigned int *e = &strategies_sw[12 * i];
    if ( ((((const unsigned char *)table)[84] & 1) && !(e[3] & 1)) || (opt_39_sw && (e[3] & 2)) )
      NEED(e[4] == 0xffffffffu && e[5] == 0xffffffffu);
    else
    {
      TAKE(INV_DRIVER_SWITCH_SCORE, table);
      NEED(c->b == (unsigned int)action && c->c == (unsigned int)&e[4] && c->d == e[1]);
    }
    NEED(e[6] == (e[4] == 0xffffffffu || e[5] == 0xffffffffu ? 0xffffffffu : e[4] * (e[5] + 1)));
    if ( opt_3a_sw )
      return -1;   /* (the score dump) */
  }
  for ( j = 0; j < 5; ++j )
  {
    const unsigned int *e = &strategies_sw[12 * j];
    NEED(!e[11]);
    if ( e[4] < best_space || (e[4] == best_space && strategies_sw[12 * smallest + 5] > e[5]) )
      best_space = e[4], smallest = j;
    if ( (((unsigned long long)(unsigned int)best_time << 32) | strategies_sw[12 * fastest + 4]) > (((unsigned long long)e[5] << 32) | e[4]) )
      best_time = (int)e[5], fastest = j;
    if ( e[6] < best_total || (e[6] == best_total && strategies_sw[12 * best + 4] > e[4]) )
      best_total = e[6], best = j;
  }
  chosen = opt_25_sw ? smallest : best;
  if ( ((const unsigned char *)table)[85] )
  {
    unsigned int forced = (unsigned int)((signed char)((const unsigned char *)table)[85] - 1);
    if ( forced >= 5 )
      return -1;
    if ( strategies_sw[12 * forced + 6] == 0xffffffffu )
      return -1;   /* (cannot force switch: report_error_with_text, a trap stub) */
    chosen = forced;
  }
  {
    unsigned int emitter = strategies_sw[12 * chosen + 2];
    int kind = emitter == (unsigned int)switch_linear_sw ? INV_DRIVER_SWITCH_LINEAR : emitter == (unsigned int)switch_direct_sw ? INV_DRIVER_SWITCH_DIRECT
               : emitter == (unsigned int)switch_sdirect_sw ? INV_DRIVER_SWITCH_SDIRECT : emitter == (unsigned int)switch_linears_sw ? INV_DRIVER_SWITCH_LINEARS
               : emitter == (unsigned int)switch_binary_sw ? INV_DRIVER_SWITCH_BINARY : -1;
    if ( kind < 0 )
      return -1;   /* (no other emitter: the table has five) */
    TAKE(kind, table);
    NEED(c->b == (unsigned int)action && c->c == (unsigned int)&strategies_sw[12 * chosen + 7]);
  }
  *taken &= ~mask;
  TAKE(INV_DRIVER_INVALIDATE_DEPENDENCY, mask);
  return 1;
}

int inv_emit_switch_member(const void *table, const void *action, const InvSwitchState *before, const InvSwitchState *after, const InvNodeAt *journal,
                           int journal_count, const InvDriverCall *calls, int count, void *work, unsigned int work_size)
{
  SwState s;
  int status;
  unsigned int taken = before->registers_taken;
  memset(&s, 0, sizeof(s));
  s.journal = journal, s.journal_count = journal_count, s.pool = work, s.pool_max = (int)(work_size / sizeof(SwNode)), s.calls = calls, s.count = count;
  status = !applied(&s) ? -1 : emitted(&s, table, action, &taken);
  if ( status == 1 )
    status = s.k == count && taken == after->registers_taken;
  tdestroy(s.root, kept);
  return status;
}

/* a compare's lines before its branch (condition code cc, label) as one of a switch's compares: condition_code
   00421dc1's preimages (inv_condition_code_generate), the one of opcode 86..91 on the switch register and a constant.
   1 with the compare in *c, 0 none.  O(inv_condition_code_generate of the lines) time, O(1) memory */
static int switch_compare(char (*lines)[INV_LINE], int count, int cc, const char *label, int reg, InvSwitchCompare *c)
{
  static char own[8][INV_LINE];
  static InvGenTree trees[8];
  InvGenState state;
  int total, n, k;
  if ( count < 1 || count > 8 )
    return 0;
  for ( k = 0; k < count; ++k )
    snprintf(own[k], INV_LINE, "%.*s", (int)strcspn(lines[k], "\n"), lines[k]), inv_lines_register_placeholders(own[k]);
  memset(&state, 0, sizeof(state)), state.wanted = -1;
  n = inv_condition_code_generate(own, count, cc, 0, &state, trees, 8, &total);
  for ( k = 0; k < n; ++k )
  {
    const InvGenNode *root = trees[k].root >= 0 ? &trees[k].node[trees[k].root] : 0;
    if ( root && root->opcode >= 86 && root->opcode <= 91 && root->left >= 0 && root->right >= 0 && trees[k].node[root->left].opcode == 10
         && trees[k].node[root->left].value == reg && trees[k].node[root->right].opcode == 8 )
    {
      c->opcode = root->opcode, c->value = trees[k].node[root->right].value;
      snprintf(c->label, sizeof(c->label), "%s", label);
      return 1;
    }
  }
  return 0;
}
/* switch_binary 00476dd8's tree at the lines (switch rule switch_binary_tree): the selector the head's lines to the
   last one writing the switch register before its first branch, then the tree's items for inv_switch_binary_generate:
   a compare and its branch (switch_compare: 86..91, the constant), a branch with no line before it (emit_jump_to_label
   of the equal code: 0, its condition), the jump (BRA: 11) and a later statement's label (-1: put_internal_label_line's
   where the tree places one).  A statement after the head is read when it has a label or falls from the one before;
   the reading stops at a statement not all items.  The tree must end with a statement: out->statements those it takes.
   1 with the cases, else 0.  O(the lines + the items' labels x the items) time, O(the items) memory */
static int binary_switch(const InvOwnerInput *in, const char (*labels)[64], int s, int reg, InvSwitchGen *out)
{
  static int whole[INV_SWITCH_CASES];   /* (an item ending its statement, the statements so far; else 0) */
  unsigned int read, written, parts, written_parts;
  int h0 = in->first[s], q, t, start, cc, load, call, n = 0, selector = h0 - 1, used;
  char label[64];
  out->cases = out->compares = 0, out->default_label[0] = 0;
  if ( inv_rules_off("switch_binary_tree") )
    return 0;
  for ( q = h0; q < in->first[s + 1] && !inv_lines_branch(in->line[q], &cc, label); ++q )
    if ( inv_split_calls_line_registers(in->line[q], &read, &written, &parts, &written_parts, &load, &call) >= 0 && (written >> reg & 1) )
      selector = q;
  if ( selector < h0 )
    return 0;
  for ( t = s, start = selector + 1; t < in->statements && n < INV_SWITCH_CASES; start = in->first[++t] )
  {
    if ( t > s && labels[t][0] )
    {
      out->compare[n].opcode = -1, out->compare[n].value = 0, whole[n] = 0;
      snprintf(out->compare[n++].label, sizeof(out->compare[0].label), "%s", labels[t]);
    }
    else if ( t > s && in->successors[2 * (t - 1)] != t )
      break;
    for ( q = start; q < in->first[t + 1] && n < INV_SWITCH_CASES; ++q )
      if ( inv_lines_branch(in->line[q], &cc, label) )
      {
        if ( q == start )
          out->compare[n].opcode = cc == 11 ? 11 : 0, out->compare[n].value = cc, snprintf(out->compare[n].label, sizeof(out->compare[0].label), "%s", label);
        else if ( cc > 10 || !switch_compare(in->line + start, q - start, cc, label, reg, &out->compare[n]) )
          break;
        whole[n++] = 0, start = q + 1;
      }
    if ( start != in->first[t + 1] || n == 0 )
      break;
    whole[n - 1] = t - s + 1;
  }
  used = inv_switch_binary_generate(out->compare, n, out);
  if ( !used || !whole[used - 1] )
    return out->cases = 0, 0;
  out->compares = used, out->statements = whole[used - 1], out->selector_lines = selector + 1 - h0;
  return out->cases > 0;
}

/* switch_prepare 0047adb9's t_gror 00420119 at the selector's last lines (one, or SWAP and a rotation: inv_t_gror) on
   the selector register: the case values' stride's exponent, its lines dropped from the selector's (switch_direct
   00477e54: span >>= the shift, the table's step 1 << it); 0 none.  `switch (x & 0x0E)` with cases 0, 2, 4, 6:
   AND.L #0xE,D0 / ROR.L #1,D0, the recorded example; traced: the original compiler trace
   analysis/phase12/traces/switch-stride-v1.txt.  O(1) */
static int rotation(char (*lines)[INV_LINE], int *count, const char *selector)
{
  char text[2 * INV_LINE];
  InvRotate rot;
  int n;
  for ( n = 2; n >= 1; --n )   /* (SWAP and a rotation first: a rotation alone after a SWAP is the pair's) */
    if ( n < *count )
    {
      snprintf(text, sizeof(text), "%s%s", n == 2 ? lines[*count - 2] : "", lines[*count - 1]);
      if ( inv_t_gror(text, &rot) && !strcmp(rot.register_name, selector) )
        return *count -= n, rot.count;
    }
  return 0;
}

/* The generating direction (the decompiler, Phase 12 task 12): emit_switch inverted at the lines of a switch block
   (genblk 004479d4's branch kind 5).  Its code: codexp(switch_rules, selector) -- the selector's lines, the switch
   rule's register (switch_rules 00470535's list, its opcode_aux_06) their result -- then the chosen strategy's: with a
   high bound switch_range's bound compare, and the cases' compares, each emit_conditional_branch 0045008c
   (condition_code 00421dc1 of make_node(opcode, the selector's copy, a constant): a compare line, or a constant's load
   and the compare; then emit_branch 0041fdbc of its condition code and the label).  So a compare is the lines after the
   branch before it, but the first: the lines after the selector's, whose last line writes the switch register
   (inv_split_calls_line_registers; the compare only reads it).  SDS debug records's statement
   table may part them (the compares are where the source's case lines are): they are the head statement's last lines
   and those of every statement after it that holds only compares, is reached by falling from the one before and has
   no label.  The strategies' inverses then: inv_switch_range_generate (a leading bound), inv_switch_linear_generate
   when every compare after it is 86 (the case list's order; switch_linears' ascending 86s give the same cases), else
   inv_switch_linears_generate; a bound compare alone (switch_range's, BHI to the default) followed by a table
   strategy's code: inv_switch_direct_generate or inv_switch_sdirect_generate; lines neither linear strategy reads:
   switch_binary's tree (binary_switch, its own reading of the lines).  The default jump after them
   (emit_jump_to_label, BRA) stays its statement's: the
   switch printed without it falls into that jump, the same code when opt_27 leaves the default jump out
   (inv_switch_linear_generate's comment).  1 with the switch in out (the selector's lines one at least, two compares
   at least), 0 none.  O(the switch's lines x inv_condition_code_generate of a compare's lines) time,
   O(INV_SWITCH_CASES) memory (out) */
static int switch_cases(const InvOwnerInput *in, const char (*labels)[64], int s, InvSwitchGen *out)
{
  unsigned int read, written, parts, written_parts;
  int reg = ((const InvRule *)inv_switch_rules_rule())->opcode_aux_06, t, q, b, k, cc, from, plain = 1, h0, load, call;
  char label[64], other[64];
  InvSwitchCompare swap;
  out->statements = out->compares = out->cases = out->selector_lines = 0, out->default_label[0] = 0;
  if ( s < 0 || s >= in->statements )
    return 0;
  /* the head's compares from its end backwards (then put in order) */
  h0 = in->first[s];
  for ( q = in->first[s + 1]; q > h0 && out->compares < INV_SWITCH_CASES && inv_lines_branch(in->line[q - 1], &cc, label) && cc <= 10; )
  {
    for ( b = q - 2; b >= h0 && !(inv_lines_branch(in->line[b], &k, other) && k <= 10); --b )
      ;
    if ( b >= h0 && switch_compare(in->line + b + 1, q - 2 - b, cc, label, reg, &out->compare[out->compares]) )
    {
      ++out->compares, q = b + 1;
      continue;
    }
    /* (the first compare: the lines after the selector's codexp, whose last line writes the switch register; the
       compare, condition_code of a node on that register, only reads it) */
    for ( b = q - 2; b >= h0 && !(inv_split_calls_line_registers(in->line[b], &read, &written, &parts, &written_parts, &load, &call) >= 0
                                  && (written >> reg & 1)); --b )
      ;
    if ( b >= h0 && switch_compare(in->line + b + 1, q - 2 - b, cc, label, reg, &out->compare[out->compares]) )
      ++out->compares, q = b + 1;
    break;
  }
  out->selector_lines = q - h0;
  for ( k = 0; k < out->compares / 2; ++k )
    swap = out->compare[k], out->compare[k] = out->compare[out->compares - 1 - k], out->compare[out->compares - 1 - k] = swap;
  /* the statements after it that only compare */
  for ( t = s + 1; out->compares && t < in->statements && !labels[t][0] && in->successors[2 * (t - 1)] == t; ++t )
  {
    int n = out->compares, start = in->first[t];
    for ( q = start; q < in->first[t + 1] && n < INV_SWITCH_CASES; ++q )
      if ( inv_lines_branch(in->line[q], &cc, label) && cc <= 10 )
      {
        if ( !switch_compare(in->line + start, q - start, cc, label, reg, &out->compare[n]) )
          break;
        ++n, start = q + 1;
      }
    if ( start != in->first[t + 1] || start == in->first[t] )
      break;
    out->compares = n;
  }
  out->statements = t - s;
  if ( out->compares == 1 && out->compare[0].opcode == 89 && out->selector_lines >= 1 && out->statements == 1 )
  {
    /* (the bound compare alone, switch_range's to the default: a table strategy's code after it -- switch_direct's
       indexed jump, or switch_sdirect's search -- read by their inverses; switch_prepare 0047adb9's base, a codexp of its
       own before the bound, read by inv_switch_prepare_generate; a shift (t_gror) not) */
    char selector[16], *last = in->line[h0 + out->selector_lines - 1];
    int used, base = 0, shift = 0, first = 0;
    snprintf(selector, sizeof(selector), "%s", register_names_es[reg]);
    if ( !inv_rules_off("switch_prepare_rotation") && (shift = rotation(in->line + h0, &out->selector_lines, selector)) )
      last = in->line[h0 + out->selector_lines - 1];   /* (t_gror after the base: switch_prepare 0047adb9 with range[0]) */
    if ( out->selector_lines >= 2 && inv_switch_prepare_generate(last, reg, &base) )
      --out->selector_lines, last = in->line[h0 + out->selector_lines - 1];   /* (switch_prepare's base: its own codexp) */
    if ( !shift && !inv_rules_off("switch_prepare_rotation") && (shift = rotation(in->line + h0, &out->selector_lines, selector)) )
      first = 1, last = in->line[h0 + out->selector_lines - 1];   /* (t_gror before the base: without range[0], the base
                                                                       in the rotated selector's units) */
    if ( !strncmp(last, "\tRO", 3) || !strncmp(last, "\tLS", 3) || !strncmp(last, "\tAS", 3) )
      return 0;   /* (another shift: not read) */
    used = inv_switch_direct_generate(in, labels, s + 1, out->compare[0].value, first ? base << shift : base, shift, selector, out->compare[0].label,
                                      out);
    if ( !used && shift )
      return 0;   /* (switch_sdirect's search with a stride: not read) */
    if ( !used )
      used = inv_switch_sdirect_generate(in, labels, s + 1, base, selector, out->compare[0].label, out);
    if ( !used )
      return 0;
    out->statements += used;
    snprintf(out->default_label, sizeof(out->default_label), "%s", out->compare[0].label);
    return out->cases > 0;
  }
  if ( out->compares >= 2 && out->selector_lines >= 1 )
  {
    from = inv_switch_range_generate(out->compare, out->compares, out);
    for ( k = from; k < out->compares; ++k )
      plain &= out->compare[k].opcode == 86;
    if ( (plain ? inv_switch_linear_generate(out->compare + from, out->compares - from, out)
                : inv_switch_linears_generate(out->compare + from, out->compares - from, out)) >= 2 )
      return 1;
  }
  return binary_switch(in, labels, s, reg, out);
}

/* (the forced strategy a reading shows: switch_linears' compares, every case a single 86 and the last an 87 to the
   default (its record where the switch falls), no range.  emit_switch 004784a2 scores the five strategies of its table
   (004ae1e8) and takes the first of the smallest (switch_linear, 'linearu', the table's first); without a range the two
   linear strategies score alike (traced: the original compiler trace with options 0x3a: linearu and linears
   score 50, space 10, time 4), and switch_linear compares 86 alone, the default jump a BRA: such code is the switch's
   forced strategy, statement 00411a57 at 1183 taking the pending mode flag apply_switch_pragma 004782ae set for `#pragma
   switch(NEXT, force_linears)`.  The table's index + 1 (linears: 3), 0 none.  O(compares)) */
static int forced_strategy(const InvSwitchGen *g)
{
  int k;
  if ( g->compares < 2 || g->compare[g->compares - 1].opcode != 87 || inv_rules_off("switch_forced_strategy") )
    return 0;
  for ( k = 0; k < g->compares - 1; ++k )
    if ( g->compare[k].opcode != 86 )
      return 0;
  return 3;
}

/* emit_switch 004784a2 at the lines (the strategies' readings above), and the width its compares take: emit_switch
   copies the switch's own type (at 60, the action's +48), the front end's, the selector's unpromoted type when every
   case value fits it (`switch (us)` of an unsigned short with case 65535 compares CMP.W #0xFFFF; with case -1, out of
   its range, CMP.L after the zero-extension; traced: the original compiler trace
   analysis/phase12/traces/switch-width-v1.txt): out->width the first compare's size (1, 2, 4; 0 none), the case
   table's values that width's (the printer converts them to the selector's type); out->forced the strategy the source
   forced (forced_strategy).  O(the switch's lines) */
int inv_emit_switch_generate(const InvOwnerInput *in, const char (*labels)[64], int s, InvSwitchGen *out)
{
  int ok = switch_cases(in, labels, s, out), q, end;
  out->width = 0, out->forced = ok ? forced_strategy(out) : 0;
  end = ok && s + out->statements <= in->statements ? in->first[s + out->statements] : 0;
  for ( q = ok ? in->first[s] : 0; q < end && !out->width; ++q )
    if ( !strncmp(in->line[q], "\tCMP.", 5) )
      out->width = in->line[q][5] == 'B' ? 1 : in->line[q][5] == 'W' ? 2 : 4;
  return ok;
}
