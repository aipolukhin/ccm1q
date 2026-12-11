/* inv_emit_switch_generate on the real switches of a compilation (the generating direction, Phase 12 task 12).

   The compiler is linked with emit_switch 004784a2, codexp 00421c63, switch_range 0047a669 and the strategies
   switch_linear 0047b01b, switch_linears 00479adb, switch_direct 00477e54, switch_sdirect 00479009 and switch_binary
   00476dd8 wrapped.  At each emit_switch call a child of the compiler, as it
   is at that moment, prints the switch's code into a scratch file (marker lines around each codexp call), then the
   truth: the strategy called, switch_range's shift, every case of the case table build_case_table left (case_table +
   4's chunks: the value case_chunk[2 i + 2], the target record case_chunk[2 i + 3], its label number at +12,
   falls_into 0040a454 of the record) and the default's label (*(switch_action[10] + 12)), each label as gensym
   004057f5 spells it.  The parent reads them and builds the switch's statements two ways: (a) the selector and every
   compare in one statement, (b) the head the selector and the first compare, every later compare (its lines to its
   branch) a statement of its own; in both the default jump (a last BRA) its own statement, a branch's comment (emit_jump_to_label's suffix)
   cut and a label at a line's start (put_stmt_label_line) dropped, as SDS debug records's lines have them.  For the linear and
   linears strategies without a shift inv_emit_switch_generate must give every case (value, and the label, or "" for a
   case going where the switch falls), the cases switch_linear left out under opt_27 aside (all to the default's label)
   and, for the strategies reading build_case_table's sorted table, the cases it trims (to the default),
   and the default's label when a compare goes to it; for the others it must give none or the truth; switch_binary's
   tree (no shift) it must read in both shapes (the exit status 1 when not, or on any difference: the rule
   switch_binary_tree's negative control).
   With `@expect switch_case_prints <n>`: each decoded case of a switch compared at a narrower width printed
   (inv_parse_operator_c_switch with the switch's own type, emit_switch's copy at the action's +48) as that type has
   the table's value (an unsigned short's 0xFFFF as 65535, a short's as -1); at least n, none wrong.
   With `@expect switch_forced <n>`: the strategy a reading says the source forced (inv_emit_switch_generate's sw.forced)
   the switch record's (+85, `#pragma switch(NEXT, force_<name>)`), at least n; a wrong one fails without it too.
   Usage: test_real_switch OPTIONS INPUT [d] (d: print each switch's captured text). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern void __cdecl emit_switch_real(int block, int action) __asm__("FUN_004784a2_real");
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
extern int __cdecl switch_range_real(int action, unsigned int *range) __asm__("FUN_0047a669_real");
extern void __cdecl switch_linear_real(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_0047b01b_real");
extern int __cdecl switch_linears_real(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_00479adb_real");
extern int __cdecl switch_direct_real(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_00477e54_real");
extern int __cdecl switch_sdirect_real(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_00479009_real");
extern int __cdecl switch_binary_real(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_00476dd8_real");
extern int __cdecl is_statement_label_switch(unsigned char *text, int length) __asm__("FUN_00467187");
extern int __cdecl falls_into_switch(unsigned int *action, int record) __asm__("FUN_0040a454");
extern char *__cdecl gensym_switch(unsigned int label) __asm__("FUN_004057f5");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern const char *register_names_switch[] __asm__("PTR_DAT_004abf78");
extern const char *register_placeholders_switch[] __asm__("PTR_DAT_004ac0a8");
extern unsigned char register_count_switch __asm__("DAT_004ac10c");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
void _exit(int code);
int on_exit(void (*function)(int, void *), void *argument);
void *bsearch(const void *key, const void *base, unsigned int n, unsigned int size, int (*compare)(const void *, const void *));
char *strstr(const char *text, const char *part);

static int marking, strategy, shift, dump, wanted_decoded = -1;
static int truth_kind = -1, case_prints, case_prints_wrong, wanted_case_prints = -1;   /* (the switch's own type, emit_switch's
                                                                 copy at the action's +48; the printed cases checked against it) */
static int switches, captured, decoded[2], checked[2], strategies[6], mismatches, printed, binary_missed;

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* codexp with marker lines around it in the capture child.  O(1) besides the call */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  int r;
  if ( !marking )
    return codexp_real(rule, node);
  lib_fputs("\001codexp\n", asm_output);
  r = codexp_real(rule, node);
  lib_fputs("\001end\n", asm_output);
  return r;
}
int __cdecl switch_range_wrapper(int action, unsigned int *range) __asm__("FUN_0047a669");
int __cdecl switch_range_wrapper(int action, unsigned int *range)
{
  return shift = switch_range_real(action, range);
}
void __cdecl switch_linear_wrapper(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_0047b01b");
void __cdecl switch_linear_wrapper(unsigned int table, unsigned int *action, unsigned int *range)
{
  strategy = 1;
  switch_linear_real(table, action, range);
}
int __cdecl switch_linears_wrapper(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_00479adb");
int __cdecl switch_linears_wrapper(unsigned int table, unsigned int *action, unsigned int *range)
{
  strategy = 2;
  return switch_linears_real(table, action, range);
}
int __cdecl switch_direct_wrapper(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_00477e54");
int __cdecl switch_direct_wrapper(unsigned int table, unsigned int *action, unsigned int *range)
{
  strategy = 3;
  return switch_direct_real(table, action, range);
}
int __cdecl switch_sdirect_wrapper(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_00479009");
int __cdecl switch_sdirect_wrapper(unsigned int table, unsigned int *action, unsigned int *range)
{
  strategy = 4;
  return switch_sdirect_real(table, action, range);
}

int __cdecl switch_binary_wrapper(unsigned int table, unsigned int *action, unsigned int *range) __asm__("FUN_00476dd8");
int __cdecl switch_binary_wrapper(unsigned int table, unsigned int *action, unsigned int *range)
{
  strategy = 5;
  return switch_binary_real(table, action, range);
}

#define SWITCH_LINES 4096
typedef struct { int value, falls; char label[64]; } TruthCase;
static char raw[SWITCH_LINES][INV_LINE], code[SWITCH_LINES][INV_LINE], label_before[SWITCH_LINES][64];   /* (an internal label at a line) */
static TruthCase truth[INV_SWITCH_CASES];
static int truth_count, truth_strategy, truth_shift, default_falls;
/* (`@expect switch_forced <n>`: the strategy the source forced, the switch record's +85 (statement 00411a57 at 1183, the
   pending mode flag of `#pragma switch(NEXT, force_<name>)`), against the reading's sw.forced: every reading's the
   truth's, at least n read) */
static int truth_forced, forced_read, forced_wrong, wanted_forced = -1;
static char default_label[64];
static InvSwitchGen sw;

/* (bsearch's order of the truth's cases by value) */
static int by_truth_value(const void *a, const void *b)
{
  int x = ((const TruthCase *)a)->value, y = ((const TruthCase *)b)->value;
  return (x > y) - (x < y);
}

/* the statements of one shape over the code lines (selector: the first codexp's lines), inv_emit_switch_generate, and
   its switch against the truth: 1 equal, 0 none decoded, -1 a difference.  O(lines + cases log cases) */
static int shape(int lines, int selector, int each, const char *name)
{
  static int first[SWITCH_LINES + 2], successors[2 * SWITCH_LINES + 4];
  static char labels[SWITCH_LINES + 2][64], tail_label[64];
  InvOwnerInput in;
  int s = 0, q, k, tail = lines > 0 && !strncmp(code[lines - 1], "\tBRA\t", 5), bad = 0, mask;
  char text[512];
  memset(&in, 0, sizeof(in));
  first[0] = 0;
  /* (a): the head to the last compare; (b): the head to its first compare's branch, then a statement per compare (to
     its branch) */
  for ( q = selector; q < lines - tail; ++q )
    if ( each && code[q][1] == 'B' && strncmp(code[q], "\tBRA\t", 5) && q + 1 < lines - tail && !label_before[q + 1][0] )
      first[++s] = q + 1;
    else if ( label_before[q][0] && q > first[s] )
      first[++s] = q;   /* (an internal label starts a statement: SDS debug records's blocks) */
  first[++s] = lines - tail;
  if ( tail )
    first[++s] = lines;
  in.lines = lines, in.line = code, in.statements = s, in.first = first, in.successors = successors;
  for ( k = 0; k < s; ++k )
    snprintf(labels[k], 64, "%s", label_before[first[k]]);
  inv_lines_statement_flow(code, first, s, (const char (*)[64])labels, successors);
  if ( !inv_emit_switch_generate(&in, labels, 0, &sw) )
    return 0;
  if ( tail )
    snprintf(tail_label, sizeof(tail_label), "%.*s", (int)strcspn(code[lines - 1] + 5, "\n"), code[lines - 1] + 5);
  for ( q = selector, mask = -1; q < lines && mask == -1; ++q )
    if ( !strncmp(code[q], "\tCMP.", 5) )
      mask = code[q][5] == 'B' ? 0xFF : code[q][5] == 'W' ? 0xFFFF : -1, q = lines;   /* (the case table keeps the selector's width) */
  for ( k = 0; k < sw.cases; ++k )
  {
    TruthCase key, *t;
    key.value = mask == -1 ? sw.case_[k].value : sw.case_[k].value & mask;
    t = bsearch(&key, truth, (unsigned int)truth_count, sizeof(TruthCase), by_truth_value);
    if ( !t || (sw.case_[k].label[0] ? strcmp(sw.case_[k].label, t->label) : !t->falls && !(truth_strategy == 5 && tail && !strcmp(t->label, tail_label))) )
      bad = 1;   /* (another strategy's leaf in the linears' form -- emit_binary_tree's compare to the default and jump to the
                    case -- reads as a case going where the switch falls into that jump: the same code) */
  }
  if ( sw.cases != truth_count && !(truth_strategy == 1 && sw.cases < truth_count) )
    bad = 1;   /* (switch_linear under opt_27: the trailing cases to the default left out) */
  if ( sw.default_label[0] && strcmp(sw.default_label, default_label) )
    bad = 1;
  if ( !bad && mask != -1 && truth_kind >= 0 )
  {
    /* (`@expect switch_case_prints <n>`: each decoded case printed as the switch's type has its table value, the compares'
       width zero- or sign-extended by the type: inv_parse_operator_c_switch with the selector's kind) */
    static char cases_text[16384];
    char want[48];
    const InvType *type = inv_inst_kind_type(truth_kind);
    int is_unsigned = type && (type->kind_qualifiers & 0x20);
    unsigned int m = (unsigned int)mask;
    if ( inv_parse_operator_c_switch("s", truth_kind, &sw, cases_text, sizeof(cases_text)) > 0 )
      for ( k = 0; k < sw.cases; ++k )
      {
        unsigned int v = (unsigned int)sw.case_[k].value & m;
        snprintf(want, sizeof(want), " case %d:", is_unsigned ? (int)v : (int)((v ^ ((m >> 1) + 1u)) - ((m >> 1) + 1u)));
        ++case_prints;
        if ( !strstr(cases_text, want) )
          ++case_prints_wrong, say("WRONG CASE PRINT: no"), say(want), say(" in "), say(cases_text), say("\n");
      }
  }
  if ( !bad && sw.forced )
  {
    /* (the forced strategy the reading names: the record's) */
    if ( sw.forced == truth_forced )
      ++forced_read;
    else
      ++forced_wrong, snprintf(text, sizeof(text), "WRONG FORCED (%s) switch %d: read %d, the record's %d\n", name, switches, sw.forced, truth_forced), say(text);
  }
  if ( bad && printed++ < 8 )
  {
    snprintf(text, sizeof(text), "MISMATCH (%s) switch %d strategy %d: %d cases decoded (truth %d), default %s (truth %s%s)\n", name, switches,
             truth_strategy, sw.cases, truth_count, sw.default_label, default_label, default_falls ? ", falls" : "");
    say(text);
    for ( k = 0; k < sw.cases && k < 12; ++k )
      snprintf(text, sizeof(text), "  case %d: %s\n", sw.case_[k].value, sw.case_[k].label[0] ? sw.case_[k].label : "(falls)"), say(text);
  }
  return bad ? -1 : 1;
}

/* a captured line's register placeholders written as the output stage writes them (peep_subst_registers 00466fd7, the
   shift map the identity): SDS debug records's lines have the names.  O(line x registers) */
static void named_registers(char *line)
{
  static char out[INV_LINE];
  char *at;
  int r;
  for ( r = 0; r < register_count_switch; ++r )
    while ( register_placeholders_switch[r] && register_names_switch[r] && (at = strstr(line, register_placeholders_switch[r])) )
    {
      snprintf(out, sizeof(out), "%.*s%s%s", (int)(at - line), line, register_names_switch[r], at + strlen(register_placeholders_switch[r]));
      snprintf(line, INV_LINE, "%s", out);
    }
}

/* (a compare's word immediate with its top bit set spelled as the image's disassembly spells it, signed: the compiler's
   `CMP.W #0xFFFF,D0` is SDS debug records's `CMP.W #-1,D0` (decomp_e2e's adapter); a byte's not yet: the strategies' readings
   order the values unsigned, a0's switches on bytes over 127 an open case).  O(line)) */
static void signed_immediate(char *line)
{
  static char out[INV_LINE];
  char *hash = strstr(line, "\t#"), *end;
  unsigned long v;
  int width = !strncmp(line, "\tCMP.W\t", 7) ? 16 : 0;
  if ( !width || !hash || hash[2] == '-' )
    return;
  v = strtoul(hash + 2, &end, 0);
  if ( end == hash + 2 || v >> width || !(v >> (width - 1) & 1) )
    return;
  snprintf(out, sizeof(out), "%.*s#%ld%s", (int)(hash + 1 - line), line, (long)v - (1L << width), end);
  snprintf(line, INV_LINE, "%s", out);
}

/* the captured file: the code lines as SDS debug records has them, the truth rows; both shapes checked.  O(lines + cases log
   cases) time, O(1) memory besides the static arrays */
static void check(int n)
{
  int k, lines = 0, selector = -1, open = 0, r;
  truth_count = 0, truth_strategy = 0, default_label[0] = 0, label_before[0][0] = 0, truth_kind = -1, truth_forced = 0;
  for ( k = 0; k < n; ++k )
  {
    char *at = raw[k];
    if ( at[0] == 1 )
    {
      if ( !strncmp(at + 1, "codexp", 6) )
        open = selector < 0;
      else if ( !strncmp(at + 1, "end", 3) && open )
        selector = lines, open = 0;
      else if ( !strncmp(at + 1, "truth ", 6) )
        sscanf(at + 7, "%d %d %d %63s", &truth_strategy, &truth_shift, &default_falls, default_label);
      else if ( !strncmp(at + 1, "type ", 5) )
        truth_kind = (int)strtol(at + 6, 0, 10);
      else if ( !strncmp(at + 1, "forced ", 7) )
        truth_forced = (int)strtol(at + 8, 0, 10);
      else if ( !strncmp(at + 1, "case ", 5) && truth_count < INV_SWITCH_CASES )
      {
        TruthCase *t = &truth[truth_count++];
        sscanf(at + 6, "%d %d %63s", &t->value, &t->falls, t->label);
      }
      continue;
    }
    if ( at[0] == '_' )
    {
      /* a label: an internal one (a table's, the search's) starts the next statement; a statement label not */
      int length = (int)strcspn(at, "\t");
      if ( !is_statement_label_switch((unsigned char *)at, length) && lines < SWITCH_LINES )
        snprintf(label_before[lines], 64, "%.*s", length, at);
      at += length;
    }
    if ( at[0] != '\t' || at[1] == ';' || lines >= SWITCH_LINES )
      continue;
    snprintf(code[lines], INV_LINE, "%s", at);
    if ( lines + 1 < SWITCH_LINES )
      label_before[lines + 1][0] = 0;
    if ( strstr(code[lines], "\t;") )
      *strstr(code[lines], "\t;") = 0;
    named_registers(code[lines]), signed_immediate(code[lines]);
    snprintf(code[lines] + strlen(code[lines]), INV_LINE - strlen(code[lines]), "\n");
    ++lines;
  }
  if ( truth_strategy != 1 )
  {
    /* (the sorted table the other strategies read leaves out the cases to the default: build_case_table 004789c9's
       trim loop, an entry whose record is switch_record + 40) */
    int kept = 0;
    for ( k = 0; k < truth_count; ++k )
      if ( strcmp(truth[k].label, default_label) )
        truth[kept++] = truth[k];
    truth_count = kept;
  }
  qsort(truth, (unsigned int)truth_count, sizeof(TruthCase), by_truth_value);
  ++strategies[truth_strategy < 6 ? truth_strategy : 0];
  if ( selector < 1 )
    return;   /* (the selector already in the switch register: no line to print the switch with) */
  for ( k = 0; k < 2; ++k )
  {
    r = shape(lines, selector, k, k ? "a statement per compare" : "one statement");
    if ( truth_strategy && !truth_shift )
      ++checked[k], decoded[k] += r > 0, mismatches += r < 0, binary_missed += truth_strategy == 5 && r <= 0;
    if ( truth_strategy && !truth_shift && !r && k == (truth_strategy >= 3) && printed++ < 8 )
    {
      /* (diagnostics: a switch of those strategies not read: its lines) */
      char text[INV_LINE + 64];
      int q;
      snprintf(text, sizeof(text), "NOT DECODED switch %d strategy %d (selector %d lines):\n", switches, truth_strategy, selector), say(text);
      for ( q = 0; q < lines; ++q )
        say("  "), say(code[q]);
    }
    else
      mismatches += r < 0;
  }
}

/* emit_switch: a child prints the switch and the truth, the parent checks them, then the real call.  O(the switch's
   code + its cases) */
void __cdecl emit_switch_wrapper(int block, int action) __asm__("FUN_004784a2");
void __cdecl emit_switch_wrapper(int block, int action)
{
  const char *path = inv_inst_scratch_path("switch.s");
  int pid = fork(), status = -1, n = 0;
  ++switches;
  if ( pid == 0 )
  {
    unsigned int *a = (unsigned int *)action, *chunk;
    unsigned int i;
    char row[160];
    inv_inst_child_begin();
    marking = 1, strategy = 0, shift = 0;
    asm_output = lib_fopen(path, "w");
    emit_switch_real(block, action);
    marking = 0;
    snprintf(row, sizeof(row), "\001truth %d %d %d _%s\n", strategy, shift, falls_into_switch(a, (int)a[10]), gensym_switch(*(unsigned int *)(a[10] + 12)));
    lib_fputs(row, asm_output);
    snprintf(row, sizeof(row), "\001type %d\n", inv_inst_type_kind((const InvType *)(unsigned long)a[12]));   /* (emit_switch's type, +48) */
    lib_fputs(row, asm_output);
    snprintf(row, sizeof(row), "\001forced %d\n", ((const unsigned char *)(unsigned long)block)[85]);   /* (the forced strategy, +85) */
    lib_fputs(row, asm_output);
    for ( chunk = *(unsigned int **)(block + 4); chunk; chunk = (unsigned int *)*chunk )
      for ( i = 0; i < chunk[1]; ++i )
      {
        snprintf(row, sizeof(row), "\001case %d %d _%s\n", (int)chunk[2 * i + 2], falls_into_switch(a, (int)chunk[2 * i + 3]),
                 gensym_switch(*(unsigned int *)(chunk[2 * i + 3] + 12)));
        lib_fputs(row, asm_output);
      }
    lib_fclose(asm_output);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  if ( status == 0 )
  {
    FILE *in = lib_fopen(path, "r");
    while ( in && n < SWITCH_LINES && lib_fgets(raw[n], INV_LINE, in) )
      raw[n][strcspn(raw[n], "\n")] = 0, ++n;
    if ( in )
      lib_fclose(in);
    ++captured;
    if ( dump )
    {
      int k;
      for ( k = 0; k < n; ++k )
        say(raw[k][0] == 1 ? "  # " : "  "), say(raw[k] + (raw[k][0] == 1)), say("\n");
    }
    check(n);
  }
  emit_switch_real(block, action);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[512];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "switch: %d calls, %d captured (strategies: linear %d, linears %d, direct %d, sdirect %d, binary %d, other %d); the "
           "five without a shift: one statement %d/%d decoded, a statement per compare %d/%d; mismatches %d, binary not decoded %d\n", switches,
           captured, strategies[1], strategies[2], strategies[3], strategies[4], strategies[5], strategies[0], decoded[0], checked[0], decoded[1],
           checked[1], mismatches, binary_missed);
  say(text);
  snprintf(text, sizeof(text), "switch case prints: %d checked, %d wrong\n", case_prints, case_prints_wrong);
  say(text);
  snprintf(text, sizeof(text), "switch forced strategies: %d read, %d wrong\n", forced_read, forced_wrong);
  say(text);
  if ( mismatches || binary_missed || (wanted_decoded >= 0 && decoded[0] + decoded[1] < wanted_decoded)
       || (wanted_case_prints >= 0 && (case_prints_wrong || case_prints < wanted_case_prints)) || forced_wrong
       || (wanted_forced >= 0 && forced_read < wanted_forced) )
    _exit(1);   /* (a negative control: a switch read wrong, or switch_binary's tree not read, or fewer read than the input's
                   `@expect switch_decoded <n>`, both shapes counted) */
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  FILE *in = lib_fopen(argv[2], "r");
  static char line[4096];
  const char *at;
  while ( in && lib_fgets(line, sizeof(line), in) )
    if ( (at = strstr(line, "@expect switch_decoded ")) )
      wanted_decoded = (int)strtol(at + 23, 0, 10);   /* (the input's expectation: at least n switch shapes read) */
    else if ( (at = strstr(line, "@expect switch_case_prints ")) )
      wanted_case_prints = (int)strtol(at + 27, 0, 10);   /* (at least n cases printed in the switch's type, none wrong) */
    else if ( (at = strstr(line, "@expect switch_forced ")) )
      wanted_forced = (int)strtol(at + 22, 0, 10);   /* (at least n forced strategies read, none wrong) */
  if ( in )
    lib_fclose(in);
  on_exit(report, 0);
  dump = argc > 3 && argv[3][0] == 'd';
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
