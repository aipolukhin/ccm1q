/* inv_crunch_conditional_arms on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The truth: the source.  A function named cond_* holds one conditional expression among a call's arguments with pops
   pending before it and a release after it (crunch 00421eaf's labels keep the count: traced, cond-pop-v1.txt); one named
   ifelse_* the if / else of two calls opt_tail 0047d3a0 merges (its arms' pushes, one call at the join); one named
   lossy_* a conditional expression with no pops pending (the two readings alike, lossy_rules.md).  genblk 004479d4's
   code of each function (the statement markers as in test_real_block_copy.c), its statements as SDS debug records's blocks: the
   compilation must give as many expressions (role 4, 1, 2, 3) as its cond_* functions, each in a function whose join
   is followed by a release (exit 1 otherwise); the expression's pieces must merge (inv_crunch_conditional_merge on
   constant trees of the shapes the core holds).  With the input's `@expect unmerged_tails <n>` (the lossy point of
   opt_tail 0047d3a0, lossy_rules.md: the pairs no release tells apart, read as if / else; trace unmerged-tail-v1.txt)
   the names' count is not asked: each function is read again with inv_crunch_unmerged_tail_reading, which must make
   exactly its counted pairs (inv_crunch_unmerged_tails) expressions, at least n of them in the compilation.  With
   `@expect assigned_conditionals <n>`: inv_remove_sides_assigned_conditionals finds at least n `if ((v = c ? a : b))`
   in the compilation, and their merge holds on the core's shapes.  With `@expect merged_negations <n>`: a merge of a
   test that is a negation (a bit's test's branch, `!(x & 1)`) gives the negation's operand as the condition, at least
   n of them (one per function with an expression).
   Usage: test_real_conditional OPTIONS INPUT (synthetic-conditional-args.i, synthetic-unmerged-tail.i) */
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
char *getenv(const char *name);

static int capturing, functions, found, expected, wrong, wanted_unmerged = -1, unmerged, wanted_assigned = -1, assigned;
static int wanted_negations = -1, negations;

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
static char raw[COPY_LINES][INV_LINE], code[COPY_LINES][INV_LINE];
static int first[COPY_STATEMENTS + 1], successors[2 * COPY_STATEMENTS], role[COPY_STATEMENTS], test_of[COPY_STATEMENTS];
static char labels[COPY_STATEMENTS][64], names[64][64];
static int name_count;
static const char *input_path;

/* the source's function definitions ("void name(" or "int name(" at a line's start): the cond_* ones counted; the
   expectation `@expect unmerged_tails <n>` read.  O(the input) */
static void read_names(void)
{
  static char line[1024];
  const char *at;
  FILE *in = lib_fopen(input_path, "r");
  while ( in && name_count < 64 && lib_fgets(line, sizeof(line), in) )
    if ( (at = strstr(line, "@expect unmerged_tails ")) )
      wanted_unmerged = (int)strtol(at + 23, 0, 10);
    else if ( (at = strstr(line, "@expect assigned_conditionals ")) )
      wanted_assigned = (int)strtol(at + 30, 0, 10);
    else if ( (at = strstr(line, "@expect merged_negations ")) )
      wanted_negations = (int)strtol(at + 25, 0, 10);
    else if ( (sscanf(line, "void %63[A-Za-z0-9_](", names[name_count]) == 1 || sscanf(line, "int %63[A-Za-z0-9_](", names[name_count]) == 1)
              && !strchr(line, ';') )
      expected += !strncmp(names[name_count++], "cond_", 5);
  if ( in )
    lib_fclose(in);
  input_path = 0;
}

/* the function's statements (as test_real_block_copy.c builds them), its conditional expressions against its name.
   O(lines x expressions) */
static void check(int count)
{
  InvOwnerInput in;
  int k, s = -1, n = 0, symbol = -1, sym, data = 0, start = 1, cc, q, roles = 0, dropping = 0;
  char pending[64] = "", label[64], row[256];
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
    if ( !strncmp(l, ".++", 3) || !strncmp(l, ".+-", 3) )
      dropping = l[2] == '+';   /* (peep 004667cf drops a drop region's lines: the final text's, SDS debug records's) */
    if ( data || l[0] == '.' || dropping )
      continue;
    if ( l[0] == '_' )
    {
      int length = (int)strcspn(l, "\t");
      if ( !is_statement_label_test((unsigned char *)l, length) )
        snprintf(pending, sizeof(pending), "%.*s", length, l), start = 1;
      l += length;
    }
    if ( l[0] != '\t' || l[strspn(l, "\t")] == ';' || l[1] == '.' )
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
  inv_crunch_unmerged_tails = 0;
  inv_crunch_conditional_arms(&in, (const char (*)[64])labels, role, test_of);
  for ( q = 0; q <= s; ++q )
    roles += role[q] == 4;
  found += roles;
  if ( wanted_assigned >= 0 )
  {
    /* (the assigned conditionals found, and their merge on the core's shapes: a comparison, ASSIGN(D7, constant) each
       arm, the join's D6 == 0: the join's condition over ASSIGN(D7, ?:)) */
    static int arole[COPY_STATEMENTS], atest[COPY_STATEMENTS], avalue[COPY_STATEMENTS];
    int found_here = inv_remove_sides_assigned_conditionals(&in, (const char (*)[64])labels, arole, atest, avalue);
    InvTree c, a, b, j, out;
    assigned += found_here;
    c.count = a.count = b.count = j.count = 0;
    c.root = inv_inst_tree_add(&c, 86, 4, 0, inv_inst_tree_add(&c, 8, 4, 1, -1, -1), inv_inst_tree_add(&c, 8, 4, 2, -1, -1));
    a.root = inv_inst_tree_add(&a, OP_ASSIGN, 2, 0, inv_inst_tree_add(&a, OP_REG, 2, 7, -1, -1), inv_inst_tree_add(&a, 8, 2, 7, -1, -1));
    b.root = inv_inst_tree_add(&b, OP_ASSIGN, 2, 0, inv_inst_tree_add(&b, OP_REG, 2, 7, -1, -1), inv_inst_tree_add(&b, 8, 2, 8, -1, -1));
    j.root = inv_inst_tree_add(&j, 86, 2, 0, inv_inst_tree_add(&j, OP_REG, 2, 6, -1, -1), inv_inst_tree_add(&j, 8, 2, 0, -1, -1));
    if ( found_here && (!inv_remove_sides_assigned_conditional_merge(&c, &a, &b, &j, 6, &out) || out.node[out.root].opcode != 86
                        || out.node[out.node[out.root].left].opcode != OP_ASSIGN
                        || out.node[out.node[out.node[out.root].left].right].opcode != OP_CONDITIONAL) )
      ++wrong, say("the assigned conditional's merge failed\n");
  }
  if ( wanted_unmerged >= 0 )
  {
    /* (the lossy reading: exactly the counted pairs more) */
    int alike = inv_crunch_unmerged_tails, more = 0;
    inv_crunch_unmerged_tail_reading = 1;
    inv_crunch_conditional_arms(&in, (const char (*)[64])labels, role, test_of);
    inv_crunch_unmerged_tail_reading = 0;
    for ( q = 0; q <= s; ++q )
      more += role[q] == 4;
    unmerged += alike;
    if ( more - roles != alike )
      ++wrong, snprintf(row, sizeof(row), "function %d: %d pairs counted, the lossy reading %d expressions more\n", functions, alike, more - roles), say(row);
    inv_crunch_conditional_arms(&in, (const char (*)[64])labels, role, test_of);
  }
  if ( getenv("COND_DUMP") )
  {
    snprintf(row, sizeof(row), "FUNCTION %d: %d statements, %d expressions\n", functions, s + 1, roles), say(row);   /* (diagnostics) */
    for ( q = 0; q <= s; ++q )
    {
      snprintf(row, sizeof(row), "  S%d [%s] succ %d %d:", q, labels[q], successors[2 * q], successors[2 * q + 1]), say(row);
      for ( k = first[q]; k < first[q + 1]; ++k )
        say(" "), say(code[k]);
      say("\n");
    }
  }
  if ( roles )
  {
    /* (the merge on the core's shapes: a comparison, PUSH(constant) each arm) */
    InvTree c, a, b, out;
    c.count = a.count = b.count = 0;
    c.root = inv_inst_tree_add(&c, 86, 4, 0, inv_inst_tree_add(&c, 8, 4, 1, -1, -1), inv_inst_tree_add(&c, 8, 4, 2, -1, -1));
    a.root = inv_inst_tree_add(&a, OP_PUSH, 4, 0, inv_inst_tree_add(&a, 8, 4, 7, -1, -1), -1);
    b.root = inv_inst_tree_add(&b, OP_PUSH, 4, 0, inv_inst_tree_add(&b, 8, 4, 8, -1, -1), -1);
    if ( !inv_crunch_conditional_merge(&c, &a, &b, &out) || out.node[out.root].opcode != OP_PUSH
         || out.node[out.node[out.root].left].opcode != OP_CONDITIONAL )
      ++wrong, say("the merge failed\n");
    if ( wanted_negations >= 0 )
    {
      /* (a bit's test, its branch's condition a negation `!(x & 1)`: the merged condition no negation of it, the AND
         itself; `@expect merged_negations <n>`: n such merges) */
      InvTree d;
      int x;
      d.count = 0;
      x = inv_inst_tree_add(&d, 83, 4, 0, inv_inst_tree_add(&d, 8, 4, 5, -1, -1), inv_inst_tree_add(&d, 8, 4, 1, -1, -1));
      d.root = inv_inst_tree_add(&d, OP_LNOT, 4, 1, x, -1);
      negations += inv_crunch_conditional_merge(&d, &a, &b, &out)
                   && out.node[out.node[out.node[out.root].left].left].opcode == 83;
    }
  }
}

/* genblk: the function's code into the scratch file, read back and checked.  O(the function's code) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("conditional.s");
  FILE *saved = asm_output, *in;
  int r, n = 0;
  if ( input_path )
    read_names();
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
  wrong += wanted_unmerged >= 0 ? unmerged < wanted_unmerged : found != expected;
  wrong += wanted_assigned >= 0 && assigned < wanted_assigned;
  wrong += wanted_negations >= 0 && negations < wanted_negations;
  snprintf(text, sizeof(text), "conditional: %d functions, %d expressions found, %d expected, %d unmerged tails, %d wrong\n", functions, found, expected,
           unmerged, wrong);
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
  (void)argc;
  input_path = argv[2];
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
