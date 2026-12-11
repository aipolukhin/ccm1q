/* inv_statement_while_generate on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The truth: statement 00411a57's loop entries.  A while's (ccm1q_prepare_node_record 004147b4) and a for's
   (ccm1q_set_node_record 00408cb8) entry block gets exit 7 (+0x24), or 2 when the condition tests or contains a call;
   genblk 004479d4 prints exits 2 and 7 alike (its lines 683-690: emit_jump_to_label 00450010 of BRA and the target
   block's (+0x28) emission label (+0xc)).  add_preheader 0046a850 (its lines 70-85) puts a preheader after an outside
   predecessor jumping into a loop (exit 2, or 7 falling into the loop): the predecessor exit 1, the preheader exit 2
   to the header; such a preheader after an exit 7 entry is an entry too.  The blocks with exit 7 when genblk begins
   (word 0 the next) and those preheaders, and the label
   text gensym 004057f5 gives each jump emit_jump_to_label prints to one's target: the loops' test labels.  genblk's
   code of each function goes into a scratch file and becomes SDS debug records's statements as in test_real_block_copy.c (a
   source line's first statement label, an internal label, after a branch); inv_statement_while_generate's loops on
   them give their test statements' labels.  A loop the inverse finds whose label is no exit 7 entry's test is a call
   condition's (exit 2: the test statement calls) or wrong (exit 1); an entry's loop it leaves (its test or body
   labelled for another branch too: a continue, a goto) is counted.  synthetic-while.i's w8 is a goto loop whose
   entry (exit 2) opt_tail 0047d3a0 merged with the body's tail: its lines are no loop's shape.
   Usage: test_real_while OPTIONS INPUT [d] */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int __cdecl debug_line_wanted_real(int line_symbol) __asm__("FUN_0047b536_real");
extern int __cdecl emit_pending_label_real(int current_label, int pending, int statement_label) __asm__("FUN_004478f9_real");
extern void __cdecl emit_jump_to_label_real(int condition, unsigned int label_number, char *suffix) __asm__("FUN_00450010_real");
extern char *__cdecl gensym_while(unsigned int label_number) __asm__("FUN_004057f5");
extern int __cdecl add_preheader_real(int *first_block, int *loop_record) __asm__("FUN_0046a850_real");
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

#define WHILE_ENTRIES 256
static int dump, capturing;
static int functions, entries, found, calls, left, wrong;
static const unsigned char *entry_block[WHILE_ENTRIES];
static int entry_count, test_count, preheader_count;
static char tests[WHILE_ENTRIES][64];
static const unsigned char *preheader[WHILE_ENTRIES];

/* add_preheader: a preheader put after an exit 7 entry of the loop (header loop_record[3]) is the entry.  O(blocks)
   besides the call */
int __cdecl add_preheader_wrapper(int *first_block, int *loop_record) __asm__("FUN_0046a850");
int __cdecl add_preheader_wrapper(int *first_block, int *loop_record)
{
  static const unsigned char *sevens[WHILE_ENTRIES];
  const unsigned char *b, *made;
  int n = 0, k;
  for ( b = (const unsigned char *)first_block; b && n < WHILE_ENTRIES; b = *(const unsigned char *const *)b )
    if ( b[36] == 7 && *(const int *)(b + 40) == loop_record[3] )
      sevens[n++] = b;
  made = (const unsigned char *)add_preheader_real(first_block, loop_record);
  for ( k = 0; made && made[36] == 2 && k < n && preheader_count < WHILE_ENTRIES; ++k )
    if ( sevens[k][36] == 1 && *(const unsigned char *const *)sevens[k] == made )
    {
      preheader[preheader_count++] = made;
      break;
    }
  return (int)made;
}

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* a jump genblk prints: its label's text when it is an exit 7 entry's target's.  O(entries) besides the call */
void __cdecl emit_jump_to_label_wrapper(int condition, unsigned int label_number, char *suffix) __asm__("FUN_00450010");
void __cdecl emit_jump_to_label_wrapper(int condition, unsigned int label_number, char *suffix)
{
  int k;
  for ( k = 0; capturing && k < entry_count && test_count < WHILE_ENTRIES; ++k )
    if ( *(const unsigned char *const *)(entry_block[k] + 40) && *(const unsigned int *)(*(const unsigned char *const *)(entry_block[k] + 40) + 12) == label_number )
    {
      snprintf(tests[test_count++], 64, "_%s", gensym_while(label_number));   /* (emit_branch puts the "_") */
      break;
    }
  emit_jump_to_label_real(condition, label_number, suffix);
}

/* debug_line_wanted: the statement labels' markers (test_real_block_copy.c).  O(1) besides the call */
static int asked[64], asked_count;
int __cdecl debug_line_wanted_wrapper(int line_symbol) __asm__("FUN_0047b536");
int __cdecl debug_line_wanted_wrapper(int line_symbol)
{
  if ( line_symbol )
    asked[asked_count++ & 63] = line_symbol;
  return debug_line_wanted_real(line_symbol);
}
/* emit_pending_label: a statement label's marker with its line symbol's line.  O(1) besides the call */
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label) __asm__("FUN_004478f9");
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label)
{
  if ( capturing && pending && pending != current_label && statement_label )
  {
    char row[64];
    int k, line = -1;
    for ( k = 0; k < 64 && k < asked_count && line < 0; ++k )
      if ( *(const int *)(asked[(asked_count - 1 - k) & 63] + 12) == pending )
        line = *(const unsigned short *)(asked[(asked_count - 1 - k) & 63] + 18);
    snprintf(row, sizeof(row), "\001stmt %d\n", line);
    lib_fputs(row, asm_output);
  }
  return emit_pending_label_real(current_label, pending, statement_label);
}

#define WHILE_LINES 20000
#define WHILE_STATEMENTS 2048
static char raw[WHILE_LINES][INV_LINE], code[WHILE_LINES][INV_LINE];
static int first[WHILE_STATEMENTS + 1], successors[2 * WHILE_STATEMENTS], loop_test[WHILE_STATEMENTS];
static char labels[WHILE_STATEMENTS][64];

/* (bsearch's order of the test labels) */
static int by_label(const void *a, const void *b)
{
  return strcmp((const char *)a, (const char *)b);
}

/* the function's statements, the inverse's loops against the entries' tests.  O(lines + statements log statements) */
static void check(int count)
{
  InvOwnerInput in;
  int k, s = -1, n = 0, symbol = -1, sym, data = 0, start = 1, cc, q, loops = 0, matched = 0;
  char pending[64] = "", label[64], row[INV_LINE + 64];
  for ( k = 0; k < count && n < WHILE_LINES - 1; ++k )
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
    if ( (start || pending[0]) && s < WHILE_STATEMENTS - 2 )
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
  inv_statement_while_generate(&in, (const char (*)[64])labels, loop_test);
  for ( q = 0; q <= s; ++q )
  {
    if ( loop_test[q] < 0 )
      continue;
    int t = loop_test[q], call = 0;
    ++loops;
    for ( k = first[t]; k < first[t + 1]; ++k )
      call |= !strncmp(code[k], "\tBSR\t", 5) || !strncmp(code[k], "\tJSR\t", 5);
    if ( bsearch(labels[t], tests, (unsigned int)test_count, sizeof(tests[0]), by_label) )
      ++found, ++matched;
    else if ( call )
      ++calls;   /* (a call condition's entry: exit 2) */
    else
      ++wrong, snprintf(row, sizeof(row), "FUNCTION %d: a loop entered at statement %d, test %s: no entry's\n", functions, q, labels[loop_test[q]]), say(row);
  }
  entries += test_count, left += test_count - matched;
  if ( dump )
  {
    snprintf(row, sizeof(row), "FUNCTION %d: %d entries, %d loops\n", functions, test_count, loops), say(row);
    for ( k = 0; k < n; ++k )
      say("    "), say(code[k]);
  }
}

/* genblk: the exit 7 entries and the preheaders when it begins, its code into the scratch file (the jumps' labels
   meanwhile), read back and checked.  O(the function's code + blocks x preheaders + tests log tests) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("while.s");
  FILE *saved = asm_output, *in;
  const unsigned char *b;
  int r, n = 0, k, u = 0;
  for ( entry_count = test_count = 0, b = first_block; b && entry_count < WHILE_ENTRIES; b = *(const unsigned char *const *)b )
    for ( k = 0; k <= preheader_count; ++k )
      if ( k < preheader_count ? b == preheader[k] && b[36] == 2 : b[36] == 7 )
      {
        entry_block[entry_count++] = b;
        break;
      }
  preheader_count = 0;
  asm_output = lib_fopen(path, "w");
  capturing = 1;
  r = genblk_real(first_block);
  capturing = 0;
  lib_fclose(asm_output);
  asm_output = saved;
  in = lib_fopen(path, "r");
  while ( in && n < WHILE_LINES && lib_fgets(raw[n], INV_LINE, in) )
    raw[n][strcspn(raw[n], "\n")] = 0, ++n;
  if ( in )
    lib_fclose(in);
  qsort(tests, (unsigned int)test_count, sizeof(tests[0]), by_label);
  for ( k = 0; k < test_count; ++k )
    if ( !u || strcmp(tests[u - 1], tests[k]) )
      memmove(tests[u++], tests[k], sizeof(tests[0]));   /* (one test per label: a continue jumps there too) */
  test_count = u;
  check(n);
  return r;
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[256];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "while: %d functions, %d loop entries (exit 7), %d loops found, %d left, %d call conditions' (exit 2), %d wrong\n",
           functions, entries, found, left, calls, wrong);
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
