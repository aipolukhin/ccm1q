/* The exit of a folded last definition (the generating direction, Phase 12 task 12; inv_fold_last_generate).

   The truth: condition_code 00421dc1 itself.  fold_expressions 004431f6 has fold_last 00444704 copy a block's last
   definition over the single occurrence of its left in the exit condition, so a condition_code tree LNOT(D), D a
   definition (an assignment or an assignment operator, class 0x44, or an operation in place, class 0x80: `x = ~x`), is
   such a folded exit.  The generation, given D as the statement before and the branch on equality, must give the exit
   LNOT(D's left), the tree fold_last folds back into the truth.  The input's `@expect folds_wrong <n>` is the most wrong
   ones and `@expect folds_checked <n>` the least checked (exit 1 otherwise).
   Usage: test_real_fold_last OPTIONS INPUT (synthetic-fold-last.i) */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "tree_probe.h"
extern int __cdecl condition_code_real(void *tree, int pair) __asm__("FUN_00421dc1_real");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern unsigned char opcode_class_flags_fl[98] __asm__("DAT_004bd5a0");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);

static int checked, wrong, wanted_wrong = -1, wanted_checked = -1;

static void say(const char *s)
{
  write(2, s, strlen(s));
}

/* (a condition LNOT(D) of a folded definition D: the exit generated from D against LNOT(D's left).  O(nodes)) */
static void check(const InvTree *t)
{
  static InvTree definition, exit, want_tree;
  static char want[600], got[600];
  const InvTreeNode *r, *d;
  int f, l;
  if ( t->root < 0 || (r = &t->node[t->root])->opcode != OP_LNOT || r->left < 0 )
    return;
  d = &t->node[r->left];
  if ( d->opcode < 0 || d->opcode >= 98 || d->left < 0 )
    return;
  f = opcode_class_flags_fl[d->opcode];
  if ( (f & 0x44) != 0x44 && !(f & 0x80) )
    return;
  definition.count = 0, want_tree.count = 0;
  if ( (definition.root = inv_inst_tree_graft(&definition, t, r->left)) < 0 || (l = inv_inst_tree_graft(&want_tree, t, d->left)) < 0 )
    return;
  want_tree.root = inv_inst_tree_add(&want_tree, OP_LNOT, 4, 1, l, -1);
  inv_inst_tree_text(&want_tree, want_tree.root, want, sizeof(want));
  got[0] = 0;
  if ( inv_fold_last_generate(&definition, 1, &exit) )
    inv_inst_tree_text(&exit, exit.root, got, sizeof(got));
  ++checked;
  if ( strcmp(want, got) )
    ++wrong, say("WRONG FOLDED EXIT: want "), say(want), say(" got "), say(got[0] ? got : "none"), say("\n");
}

/* condition_code: the truth before the call, then the real one.  O(the tree's nodes) */
int __cdecl condition_code_wrapper(void *tree, int pair) __asm__("FUN_00421dc1");
int __cdecl condition_code_wrapper(void *tree, int pair)
{
  static InvTree t;
  tree_probe_read(tree, &t);
  check(&t);
  return condition_code_real(tree, pair);
}

/* (the input's `@expect folds_wrong <n>` and `@expect folds_checked <n>`.  O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect folds_wrong ")) )
      wanted_wrong = (int)strtol(at + 20, 0, 10);
    else if ( (at = strstr(line, "@expect folds_checked ")) )
      wanted_checked = (int)strtol(at + 22, 0, 10);
  if ( f )
    fclose(f);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char row[160];
  (void)status, (void)argument;
  snprintf(row, sizeof(row), "folded exits: %d checked, %d wrong\n", checked, wrong);
  say(row);
  if ( (wanted_wrong >= 0 && wrong > wanted_wrong) || (wanted_checked >= 0 && checked < wanted_checked) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrapper in place.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  (void)argc;
  on_exit(report, 0);
  read_expectations(argv[2]);
  compile[0] = "cc68000", compile[1] = argv[1], compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
