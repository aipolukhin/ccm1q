/* inv_backend_expand_rule_template_joins and the copy templates' generation on the real functions of a compilation
   (the generating direction, Phase 12 task 12).

   genblk 004479d4's code of each function, as it prints it, goes into a scratch file (the statement labels'
   markers as in test_real_opt_tail.c: debug_line_wanted 0047b536, emit_pending_label 004478f9); the statements as
   SDS debug records's blocks (a source line's first statement label, an internal label, after a branch).  Every block copy
   (a rule template's loop "$g / MOVE (r)+,(l)+ / DBF $1,$g", the rule tables at 0xb13a0, 0xb12b8, 0xb10c0) has its
   loop label start a statement: inv_backend_expand_rule_template_joins must join exactly those statements (a joined
   statement's label is a DBF's in it), and the joined statement's lines (the label a line of them, as the core's
   join_template_rows writes it), split as the core splits them (inv_split_calls_emissions: the loop's body one
   action), must give the loop's emission whole, and it must generate a structure assignment (inv_codexp_generate: an
   ASSIGN, 51) of the two objects the template's loads name.
   A copy onto the stack (a structure argument's push, the push templates at 0xae6c8 / 0xae5c0 / 0xae3d0: "SUB.L #n,A7"
   before it) is a call's argument, counted apart.
   Usage: test_real_block_copy OPTIONS INPUT [d] */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int __cdecl debug_line_wanted_real(int line_symbol) __asm__("FUN_0047b536_real");
extern int __cdecl emit_pending_label_real(int current_label, int pending, int statement_label) __asm__("FUN_004478f9_real");
extern int __cdecl is_statement_label_test(unsigned char *text, int length) __asm__("FUN_00467187");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);

static int dump, capturing;
static int functions, loops, joined, generated, pushes, wrong;

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* debug_line_wanted: the line symbols asked about, the last 64 kept (genblk gives a line action's symbol its label at
   +12 and prints that label later).  O(1) besides the call */
static int asked[64], asked_count;
int __cdecl debug_line_wanted_wrapper(int line_symbol) __asm__("FUN_0047b536");
int __cdecl debug_line_wanted_wrapper(int line_symbol)
{
  if ( line_symbol )
    asked[asked_count++ & 63] = line_symbol;
  return debug_line_wanted_real(line_symbol);
}
/* a statement label: a marker with its line symbol first.  O(1) besides the call */
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label) __asm__("FUN_004478f9");
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label)
{
  if ( capturing && pending && pending != current_label && statement_label )
  {
    char row[64];
    int k, line = -1;
    for ( k = 0; k < 64 && k < asked_count && line < 0; ++k )
      if ( *(const int *)(asked[(asked_count - 1 - k) & 63] + 12) == pending )
        line = *(const unsigned short *)(asked[(asked_count - 1 - k) & 63] + 18);   /* (the symbol of this label: its line, +18) */
    snprintf(row, sizeof(row), "\001stmt %d\n", line);
    lib_fputs(row, asm_output);
  }
  return emit_pending_label_real(current_label, pending, statement_label);
}

#define COPY_LINES 20000
#define COPY_STATEMENTS 2048
static char raw[COPY_LINES][INV_LINE], code[COPY_LINES][INV_LINE], joined_lines[64][INV_LINE];
static int first[COPY_STATEMENTS + 1], successors[2 * COPY_STATEMENTS], joins[COPY_STATEMENTS];
static char labels[COPY_STATEMENTS][64];
static InvGenTree trees[8];

/* the function's statements, the joins against the copy loops, each joined copy's generation.  O(lines + the copies'
   generation) */
static void check(int count)
{
  InvOwnerInput in;
  InvGenState state;
  int k, s = -1, n = 0, symbol = -1, sym, data = 0, start = 1, cc, q, j, total;
  char pending[64] = "", label[64], row[INV_LINE + 64];
  for ( k = 0; k < count && n < COPY_LINES - 1; ++k )
  {
    char *l = raw[k];
    if ( l[0] == 1 )
    {
      if ( sscanf(l + 1, "stmt %d", &sym) == 1 && sym >= 0 )
        start |= sym != symbol, symbol = sym;
      continue;
    }
    if ( strstr(l, "\tSECTION\t") )
    {
      data = !strstr(l, "\tSECTION\tcode");
      continue;
    }
    if ( data || l[0] == '.' )
      continue;
    if ( l[0] == '_' )
    {
      int length = (int)strcspn(l, "\t");
      if ( !is_statement_label_test((unsigned char *)l, length) )
        snprintf(pending, sizeof(pending), "%.*s", length, l), start = 1;
      l += length;
    }
    if ( l[0] != '\t' || l[strspn(l, "\t")] == ';' )
      continue;
    if ( (start || pending[0]) && s < COPY_STATEMENTS - 2 )
      first[++s] = n, snprintf(labels[s], 64, "%s", pending), pending[0] = 0, start = 0;
    snprintf(code[n++], INV_LINE, "%s\n", l);
    start |= inv_lines_branch(l, &cc, label);
  }
  ++functions;
  if ( s < 0 )
    return;
  first[s + 1] = n;
  memset(&in, 0, sizeof(in));
  in.lines = n, in.line = code, in.statements = s + 1, in.first = first, in.successors = successors;
  inv_lines_statement_flow(code, first, s + 1, (const char (*)[64])labels, successors);
  inv_backend_expand_rule_template_joins(&in, (const char (*)[64])labels, joins);
  memset(&state, 0, sizeof(state)), state.wanted = -1;
  for ( q = 0; q <= s; ++q )
  {
    int loop = 0, m = 0, g, found = 0;
    for ( k = first[q]; k < first[q + 1]; ++k )
      loop |= !strncmp(code[k], "\tDBF\t", 5) && strstr(code[k], labels[q][0] ? labels[q] : "\001");
    loops += loop, joined += joins[q] != 0;
    if ( loop != (joins[q] != 0) )
    {
      ++wrong, snprintf(row, sizeof(row), "FUNCTION %d: statement %d (%s) %s\n", functions, q, labels[q], loop ? "a copy loop not joined" : "joined, no copy loop");
      say(row);
      continue;
    }
    if ( !joins[q] )
      continue;
    for ( k = first[q - 1]; k < first[q] && !(!strncmp(code[k], "\tSUB", 4) && inv_split_calls_line_push(code[k]) > 0); ++k )
      ;
    if ( k < first[q] )
    {
      ++pushes;   /* (a structure argument's push: its call's) */
      continue;
    }
    /* (the statement before and this one as join_template_rows makes them: the label a line) */
    for ( k = first[q - 1]; k < first[q] && m < 63; ++k )
      snprintf(joined_lines[m++], INV_LINE, "%.*s", (int)strcspn(code[k], "\n"), code[k]);
    snprintf(joined_lines[m++], INV_LINE, "%s", labels[q]);
    for ( k = first[q]; k < first[q + 1] && m < 63; ++k )
      snprintf(joined_lines[m++], INV_LINE, "%.*s", (int)strcspn(code[k], "\n"), code[k]);
    {
      /* (the emission holding the loop, as the core splits the statement: inv_split_calls_emissions) */
      static char named[64][INV_LINE];
      int ends[64], roles[64], e, from = 0, c, d;
      for ( k = 0; k < m; ++k )
        snprintf(named[k], INV_LINE, "%s\n", joined_lines[k]);
      c = inv_split_calls_emissions(named, m, 0, 0, ends, roles, 64);
      for ( e = 0; dump && e < c; ++e )
        snprintf(row, sizeof(row), "  emission %d ends at %d (role %d)\n", e, ends[e], roles[e]), say(row);   /* (diagnostics) */
      for ( d = 0; d < m && strncmp(named[d], "\tDB", 3); ++d )
        ;
      for ( e = 0; e < c && ends[e] <= d; from = ends[e++] )
        ;   /* (the emission holding the DBF) */
      for ( k = from; e < c && k < ends[e]; ++k )
        snprintf(joined_lines[k - from], INV_LINE, "%s", named[k]), joined_lines[k - from][strcspn(joined_lines[k - from], "\n")] = 0;
      m = e < c ? ends[e] - from : m;
    }
    for ( k = 0; k < m; ++k )
      inv_lines_register_placeholders(joined_lines[k]);
    g = inv_codexp_generate(joined_lines, m, -1, &state, trees, 8, &total);
    for ( j = 0; j < g && !found; ++j )
      found = trees[j].root >= 0 && trees[j].node[trees[j].root].opcode == 51;
    generated += found, wrong += !found;
    if ( !found || dump )
    {
      snprintf(row, sizeof(row), "FUNCTION %d: copy at %s %s (%d trees)\n", functions, labels[q], found ? "an assignment" : "NOT generated", g), say(row);
      for ( k = 0; k < m; ++k )
        say("    "), say(joined_lines[k]), say("\n");
      if ( found )
        inv_gen_tree_text(&trees[0], trees[0].root, row, sizeof(row) - 2), say("    "), say(row), say("\n");
    }
  }
}

/* genblk: the function's code into the scratch file, read back and checked.  O(the function's code) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("block_copy.s");
  FILE *saved = asm_output, *in;
  int r, n = 0;
  asm_output = lib_fopen(path, "w");
  capturing = 1;
  r = genblk_real(first_block);
  capturing = 0;
  lib_fclose(asm_output);
  asm_output = saved;
  in = lib_fopen(path, "r");
  while ( in && n < COPY_LINES && lib_fgets(raw[n], INV_LINE, in) )
    raw[n][strcspn(raw[n], "\n")] = 0, ++n;
  if ( in )
    lib_fclose(in);
  check(n);
  return r;
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[256];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "block_copy: %d functions, %d copy loops, %d statements joined, %d generated as assignments, %d structure pushes, %d wrong\n",
           functions, loops, joined, generated, pushes, wrong);
  say(text);
  if ( wrong )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  on_exit(report, 0);
  dump = argc > 3 && argv[3][0] == 'd';
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
