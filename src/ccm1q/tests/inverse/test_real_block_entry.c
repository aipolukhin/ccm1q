/* inv_genblk_generate_entry on the real functions of a compilation (the generating direction, Phase 12 task 12).

   The truth: genblk 004479d4 itself.  The compiler is linked with genblk, restore_reuse_list 00483673 and
   emit_pending_label 004478f9 wrapped: a block genblk enters restoring a snapshot (restore_reuse_list called before the
   block's label, emit_pending_label(0, label, 0) at 370) is marked restored.  A child prints each function's code
   first (as test_real_genblk.c does); from that text alone, as the decompiler has SDS debug records's code, every internal label's
   block gives inv_genblk_generate_entry its inputs: its branches in (the branch lines naming the label), a fall-through
   into it (the instruction line before it no unconditional jump or return), whether its one branch is a conditional
   one before it.  The entry 2 must be the blocks restored, exactly (exit 1 otherwise).
   Usage: test_real_block_entry OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int __cdecl restore_reuse_list_real(void *snapshot) __asm__("FUN_00483673_real");
extern int __cdecl emit_pending_label_real(int current_label, int pending, int statement_label) __asm__("FUN_004478f9_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
int write(int fd, const void *buffer, unsigned int size);
int fork(void);
int waitpid(int pid, int *status, int options);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);

#define BE_LINES 20000
#define BE_LABELS 2048
static char code[BE_LINES][INV_LINE];
static int functions, labels_seen, restored_truth, restored_found, wrong;
static int restoring;                       /* (restore_reuse_list called, the block's label not yet emitted) */
static int restored_label[BE_LABELS], restored_count;

static void say(const char *text)
{
  write(2, text, strlen(text));
}

int __cdecl restore_reuse_list_wrapper(void *snapshot) __asm__("FUN_00483673");
int __cdecl restore_reuse_list_wrapper(void *snapshot)
{
  restoring = 1;
  return restore_reuse_list_real(snapshot);
}

/* the block's label at genblk's entry (current 0, internal label): restored or not.  O(1) */
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label) __asm__("FUN_004478f9");
int __cdecl emit_pending_label_wrapper(int current_label, int pending, int statement_label)
{
  if ( !current_label && !statement_label && pending )
  {
    if ( restoring && restored_count < BE_LABELS )
      restored_label[restored_count++] = pending;
    restoring = 0;
  }
  return emit_pending_label_real(current_label, pending, statement_label);
}

/* an internal label's number from a line starting with it ("_<octal>", put_internal_label_line; a statement label
   "_8<octal>" is none), -1 none.  O(line) */
static int internal_label(const char *line)
{
  char *end;
  long v;
  if ( line[0] != '_' || line[1] < '0' || line[1] > '7' )
    return -1;
  v = strtol(line + 1, &end, 8);
  return *end == '\t' || *end == '\n' || *end == ' ' || !*end ? (int)v : -1;
}

/* (ints ordered, qsort's and bsearch's; a pair's first int its key) */
static int by_number(const void *a, const void *b)
{
  return *(const int *)a - *(const int *)b;
}
/* the inputs of every label's block from the code and the entry against the truth.  O(lines x log labels) time,
   O(labels) memory */
static void check(int n)
{
  static int number[BE_LABELS], at[BE_LABELS], references[BE_LABELS], last[BE_LABELS], conditional[BE_LABELS], order[BE_LABELS][2];
  int k, m = 0, q;
  for ( k = 0; k < n && m < BE_LABELS; ++k )
    if ( (q = internal_label(code[k])) >= 0 )
      number[m] = q, at[m] = k, references[m] = 0, last[m] = -1, order[m][0] = q, order[m][1] = m, ++m;
  qsort(order, (unsigned int)m, sizeof(order[0]), by_number);
  for ( k = 0; k < n; ++k )
  {
    char name[64];
    int cc = -1, l;
    const int *hit;
    if ( !inv_lines_branch(code[k], &cc, name) || (l = internal_label(name)) < 0
         || !(hit = bsearch(&l, order, (unsigned int)m, sizeof(order[0]), by_number)) )
      continue;
    q = hit[1];
    ++references[q], last[q] = k, conditional[q] = cc != 0;
  }
  qsort(restored_label, (unsigned int)restored_count, sizeof(int), by_number);
  for ( q = 0; q < m; ++q )
  {
    int p = at[q] - 1, falls, entry, truth;
    char *t;
    /* (the instruction line before the label: comments, directives and statement labels aside) */
    while ( p >= 0 && (code[p][0] == '\n' || (code[p][0] == '\t' && (code[p][1] == ';' || code[p][1] == '.')) || (code[p][0] == '_' && internal_label(code[p]) < 0 && !strchr(code[p], '\t'))) )
      --p;
    t = p >= 0 ? strchr(code[p], '\t') : 0;
    falls = !(t && (!strncmp(t, "\tBRA\t", 5) || !strncmp(t, "\tJMP\t", 5) || !strncmp(t, "\tRTS", 4) || !strncmp(t, "\tRTE", 4)));
    entry = inv_genblk_generate_entry(references[q], falls, last[q] >= 0 && last[q] < at[q] && conditional[q]);
    truth = bsearch(&number[q], restored_label, (unsigned int)restored_count, sizeof(int), by_number) != 0;
    ++labels_seen, restored_truth += truth, restored_found += truth && entry == 2;
    if ( (entry == 2) != truth )
    {
      char text[INV_LINE + 96];
      ++wrong;
      snprintf(text, sizeof(text), "WRONG ENTRY: label _%o entry %d restored %d references %d falls %d\n", number[q], entry, truth, references[q], falls);
      say(text);
    }
  }
}

/* genblk: the code from a child's run, then the real run with the restores recorded.  O(the function) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("block-entry.s");
  int pid = fork(), status = -1, n = 0, r;
  FILE *in;
  if ( pid == 0 )
  {
    inv_inst_child_begin();
    asm_output = lib_fopen(path, "w");
    genblk_real(first_block);
    lib_fclose(asm_output);
    _exit(0);
  }
  waitpid(pid, &status, 0);
  in = lib_fopen(path, "r");
  while ( in && n < BE_LINES && lib_fgets(code[n], INV_LINE, in) )
    ++n;
  if ( in )
    lib_fclose(in);
  restored_count = 0, restoring = 0;
  r = genblk_real(first_block);
  ++functions;
  check(n);
  return r;
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[200];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "block entries: %d functions, %d labels, %d restored, %d found, %d wrong\n", functions, labels_seen, restored_truth,
           restored_found, wrong);
  say(text);
  if ( wrong )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  on_exit(report, 0);
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
