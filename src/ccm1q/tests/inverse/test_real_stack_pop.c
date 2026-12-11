/* inv_emit_stack_pop_generate on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The compiler is linked with genblk 004479d4, debug_line_wanted 0047b536 and emit_pending_label 004478f9 wrapped.
   genblk's code of each function, as it prints it before peep 004667cf, goes into a scratch file: emit_stack_pop
   00474913's releases inside their drop regions (begin_drop_region 00466670 ".++", end_drop_region 004666c1 ".+-"),
   or a neutralised region's (keep_drop_region 00466712 ".-+", ".--").  The final text, as SDS debug records has it, is that
   text through peep's rule for the markers (004667cf at 81-97: every line from ".++" to ".+-" left out, every '.'
   line left out): the input of inv_emit_stack_pop_generate, its statements as SDS debug records's blocks (a source line's first
   statement label: the line symbol's +18; an internal label; after a branch; test_real_opt_tail's reading).  Its
   edits put the regions back; the result must be genblk's text with each stack release's region as the core writes it
   (".++", ".+-", a neutralised one's too; the ".N" a nested call's region carries aside) and another region (a spill's
   store, spill_record_close 004815c2) as plain code when kept, absent when dropped.
   Known differences (the original compiler trace emit_stack_pop): a call's own bytes are its argument list's (split_calls'
   +0x24), which the code shows only through a release, and the pending pops start again at genblk's block labels but
   not at a conditional expression's (crunch's, inside one action), which the lines do not tell apart; so
   synthetic-blocks.i's `g2(g(4), k ? 5 : g(6))` (0x10 popped, 8 read) and synthetic-sides.i's `g2(x = k, y = h())`
   (h(void) takes none of g2's pushes) differ.  KNOWN, the count of differences an input is allowed, is the last argument.
   Usage: test_real_stack_pop OPTIONS INPUT [d|-] [KNOWN] (d: print each function's lines). */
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

static int dump, capturing, known;
static int functions, with_regions, given_back, different, printed;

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

#define POP_LINES 20000
#define POP_STATEMENTS 2048
static char raw[POP_LINES][INV_LINE], code[POP_LINES][INV_LINE], want[POP_LINES][INV_LINE], got[POP_LINES][INV_LINE];
static int first[POP_STATEMENTS + 1], successors[2 * POP_STATEMENTS];
static char labels[POP_STATEMENTS][64];
static InvStackPopEdit edits[POP_LINES];

/* the function's lines: the final text's statements (peep's marker rule), the inverse's edits applied, against
   genblk's text.  O(lines) */
static void check(int count)
{
  InvOwnerInput in;
  static char region[8][INV_LINE];
  int k, s = -1, n = 0, w = 0, g = 0, symbol = -1, sym, data = 0, start = 1, cc, dropping = 0, regions = 0, equal, in_region = 0, nr = 0;
  char pending[64] = "", label[64], row[INV_LINE + 64];
  for ( k = 0; k < count && n < POP_LINES - 1 && w < POP_LINES - 1; ++k )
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
    if ( data )
      continue;
    if ( l[0] == '.' )
    {
      /* genblk's markers: a region opens (dropped by peep, or neutralised); at its end, a stack release's region is the
         truth as the core writes it, another's (a spill's store, spill_record_close 004815c2) is plain code when kept and
         nothing when dropped -- emit_stack_pop's inverse does not make it */
      if ( !strncmp(l, ".++", 3) || !strncmp(l, ".-+", 3) )
        in_region = 1, nr = 0, dropping = l[1] == '+';
      else if ( (!strncmp(l, ".+-", 3) || !strncmp(l, ".--", 3)) && in_region )
      {
        int release = nr == 1 && inv_emit_stack_pop_release(region[0]) >= 0, r;
        in_region = 0, regions += release;
        if ( release )
          snprintf(want[w++], INV_LINE, ".++\n"), snprintf(want[w++], INV_LINE, "%s", region[0]), snprintf(want[w++], INV_LINE, ".+-\n");
        for ( r = 0; !release && !dropping && r < nr && w < POP_LINES - 1; ++r )
          snprintf(want[w++], INV_LINE, "%s", region[r]);
        for ( r = 0; !dropping && r < nr && n < POP_LINES - 1; ++r )
        {
          if ( (start || pending[0]) && s < POP_STATEMENTS - 2 )
            first[++s] = n, snprintf(labels[s], 64, "%s", pending), pending[0] = 0, start = 0;
          snprintf(code[n++], INV_LINE, "%s", region[r]);
        }
        dropping = 0;
      }
      continue;
    }
    if ( l[0] == '_' )
    {
      int length = (int)strcspn(l, "\t");
      if ( !is_statement_label_test((unsigned char *)l, length) )
        snprintf(pending, sizeof(pending), "%.*s", length, l), start = 1;
      l += length;
    }
    if ( l[0] != '\t' || l[strspn(l, "\t")] == ';' )
      continue;
    if ( in_region )
    {
      if ( nr < 8 )
        snprintf(region[nr++], INV_LINE, "%s\n", l);   /* (decided at the region's end) */
      continue;
    }
    snprintf(want[w++], INV_LINE, "%s\n", l);
    if ( (start || pending[0]) && s < POP_STATEMENTS - 2 )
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
  inv_emit_stack_pop_generate(&in, (const char (*)[64])labels, edits);
  for ( k = 0; k < n && g < POP_LINES - 4; ++k )
    if ( edits[k].edit == INV_POP_REGION || edits[k].edit == INV_POP_NESTED )
      snprintf(got[g++], INV_LINE, ".++\n"), snprintf(got[g++], INV_LINE, "%s", code[k]), snprintf(got[g++], INV_LINE, ".+-\n");
    else if ( edits[k].edit == INV_POP_DROPPED )
      snprintf(got[g++], INV_LINE, "%s", code[k]), snprintf(got[g++], INV_LINE, ".++\n"), snprintf(got[g++], INV_LINE, "%s\n", edits[k].text),
      snprintf(got[g++], INV_LINE, ".+-\n");
    else if ( edits[k].edit == INV_POP_KEEP )
      snprintf(got[g++], INV_LINE, "%s", code[k]);
  equal = g == w;
  for ( k = 0; equal && k < g; ++k )
    equal = !strcmp(got[k], want[k]);
  with_regions += regions > 0, given_back += equal && regions, different += !equal;
  if ( (!equal || dump) && printed++ < 8 )
  {
    snprintf(row, sizeof(row), "FUNCTION %d: %d regions, %s\n", functions, regions, equal ? "given back" : "DIFFERENT");
    say(row);
    for ( k = 0; k < g || k < w; ++k )
    {
      snprintf(row, sizeof(row), "  %c %-36.36s | %s", k < g && k < w && !strcmp(got[k], want[k]) ? ' ' : '*', k < g ? got[k] : "\n", k < w ? want[k] : "\n");
      row[strcspn(row, "\n")] = '|';
      say(row), say("\n");
    }
  }
}

/* genblk: the function's code into the scratch file, read back and checked.  O(the function's code) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("stack_pop.s");
  FILE *saved = asm_output, *in;
  int r, n = 0;
  asm_output = lib_fopen(path, "w");
  capturing = 1;
  r = genblk_real(first_block);
  capturing = 0;
  lib_fclose(asm_output);
  asm_output = saved;
  in = lib_fopen(path, "r");
  while ( in && n < POP_LINES && lib_fgets(raw[n], INV_LINE, in) )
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
  snprintf(text, sizeof(text), "stack_pop: %d functions, %d with drop regions, %d given back, %d different (%d known)\n", functions, with_regions, given_back,
           different, known);
  say(text);
  if ( different > known )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  on_exit(report, 0);
  dump = argc > 3 && argv[3][0] == 'd';
  known = argc > 4 ? (int)strtol(argv[4], 0, 10) : 0;
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
