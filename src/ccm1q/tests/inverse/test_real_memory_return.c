/* A value returned in memory and a mixed op-assignment on the real compiler (the generating direction, Phase 12.2
   task 12; the recorded example).

   The truth: dofunc 00445424 and split_calls 00459663 themselves.  A wrapper of dofunc keeps each function's final
   text (the peepholer's output); the function's body's first line must be the return location's spill and its last
   statement the epilogue's copy (inv_dofunc_return_memory_spill / _copy: dofunc at 405-411 and 829-836) when the
   function returns in memory (`@expect return_memory_rows <n>`: at least n functions so, none returning in memory
   otherwise).  A wrapper of split_calls reads the front end's trees (tree_probe.h): a return block's exit tree
   (kind 4, its tree at +0x30: statement 00411a57's make_address_node of the value) must print as the value
   (inv_parse_operator_c_return_value, `@expect return_memory_text <text>`), and each expression action of an
   op-assignment whose sides' type classes differ (split_compound_assignment 0044f8ea's) is rebuilt as the three trees
   the core reads of its code (the reused register's spill into an anonymous frame temporary, the split's assignment of
   the converted operation into it, the outer assignment of it into the left: inst 0044db64's last gasp and the split,
   crunch's split_constant_compound_assignments) and inv_split_compound_assignment_merge must give the action's own tree
   back, printing the expected text (`@expect mixed_compound <text>`).
   Usage: test_real_memory_return OPTIONS INPUT (synthetic-memory-return.i) */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "tree_probe.h"
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *final_output __asm__("DAT_004a26bc");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *s, FILE *stream) __asm__("_fputs");
extern InvRule *return_rule_mr __asm__("DAT_004bd688");
extern char returns_void_mr __asm__("DAT_004bd690");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);

#define MR_TEXT 4000
static char text[MR_TEXT][INV_LINE];
static int rows_found, rows_wrong, wanted_rows = -1, texts_found, texts_wrong, mixed_found, mixed_wrong;
static char wanted_text[160], wanted_mixed[160];
static int memory_seen, memory_register = -1;   /* (the function's: split_calls runs inside dofunc, before its end) */

static void say(const char *s)
{
  write(2, s, (unsigned int)strlen(s));
}

/* (the final text's code lines: no notes, directives, labels' own lines; a label's line its code.  O(1)) */
static const char *code_of(const char *l)
{
  if ( l[0] == '_' && strchr(l, '\t') )
    l += strcspn(l, "\t");
  return l[0] == '\t' && l[1] != ';' && l[1] != '\t' && l[1] != '.' && strncmp(l, "\tSECTION", 8) && strncmp(l, "\tXDEF", 5) ? l : 0;
}

/* a function's final text: the memory return's spill after the frame's lines and its copy before the frame's release.
   O(lines) */
static void check_rows(int n)
{
  static char slot[64];
  const char *code[MR_TEXT], *copy[64];
  int k, m = 0, first = 0, last, r, c = 0, spill;
  for ( k = 0; k < n; ++k )
    if ( code_of(text[k]) )
      code[m++] = code_of(text[k]);
  if ( !m || memory_register < 0 )
    return;
  r = memory_register;
  while ( first < m && (!strncmp(code[first], "\tLINK", 5) || !strncmp(code[first], "\tMOVEM.L\t", 9) || !strncmp(code[first], "\tMOVE.L \t", 9)
                        || !strncmp(code[first], "\tLEA\t-", 6) || !strncmp(code[first], "\tSUBQ.L\t#", 9)) )
    ++first;
  for ( last = m; last > first && (!strncmp(code[last - 1], "\tRT", 3) || !strncmp(code[last - 1], "\tUNLK", 5) || !strncmp(code[last - 1], "\tMOVEM.L\t(A7)+", 14)
                                   || !strncmp(code[last - 1], "\tMOVE.L \t(A7)+", 14)); --last )
    ;
  for ( k = last - 1; k > first && strstr(code[k], "(A0)") && !strstr(code[k], ",A0\n"); --k )
    ;
  for ( c = 0; k < last && c < 64; ++k )
    copy[c++] = code[k];
  spill = first < m && inv_dofunc_return_memory_spill(code[first], r, slot, sizeof(slot));
  if ( memory_seen )
  {
    if ( spill && inv_dofunc_return_memory_copy(copy, c, r, slot) )
      ++rows_found;
    else
      ++rows_wrong, say("WRONG MEMORY RETURN ROWS: "), say(first < m ? code[first] : "(none)\n");
  }
  else if ( spill )
    ++rows_wrong, say("WRONG MEMORY RETURN ROWS: a spill in a function returning in a register\n");
}

/* (a node of the core's front form added to t.  O(1)) */
static int add(InvTree *t, int opcode, int kind, int value, int left, int right)
{
  return inv_inst_tree_add(t, opcode, kind, value, left, right);
}
/* an op-assignment action of differing classes: the three trees the core reads of its code merged back.  O(nodes) */
static void check_mixed(const InvTree *tree)
{
  static InvTree trees[3];
  static char c[512], own[512];
  int ids[3] = {7, 7, 7}, l, r, t, n, plain;
  const InvTreeNode *root;
  InvNode *node;
  if ( tree->root < 0 || (root = &tree->node[tree->root])->opcode != OP_ADD_ASSIGN || root->left < 0 || root->right < 0
       || inv_inst_kind_class(tree->node[root->left].kind) == inv_inst_kind_class(tree->node[root->right].kind) )
    return;
  plain = 72;   /* (OP_ADD: backend_normalized_opcodes' first plain opcode of 52) */
  /* the spill: ASSIGN(t1, the reused register's value, the left's) */
  trees[0].count = 0, l = inv_make_binary_folded_tree_copy_into(&trees[0], tree, root->left);
  t = add(&trees[0], OP_INDIRECT, tree->node[root->left].kind, 0, add(&trees[0], OP_VARIABLE, tree->node[root->left].kind, INV_TEMPORARY | 1, -1, -1), -1);
  trees[0].root = add(&trees[0], OP_ASSIGN, tree->node[root->left].kind, 0, t, l);
  /* the split's assignment: ASSIGN(t2, CONVERT(OP(CONVERT(t1), R))) */
  trees[1].count = 0, r = inv_make_binary_folded_tree_copy_into(&trees[1], tree, root->right);
  t = add(&trees[1], OP_INDIRECT, tree->node[root->left].kind, 0, add(&trees[1], OP_VARIABLE, tree->node[root->left].kind, INV_TEMPORARY | 1, -1, -1), -1);
  n = add(&trees[1], OP_CONVERT, tree->node[root->right].kind, 0, t, -1);
  n = add(&trees[1], plain, tree->node[root->right].kind, 0, n, r);
  n = add(&trees[1], OP_CONVERT, tree->node[root->left].kind, 0, n, -1);
  t = add(&trees[1], OP_INDIRECT, tree->node[root->left].kind, 0, add(&trees[1], OP_VARIABLE, tree->node[root->left].kind, INV_TEMPORARY | 2, -1, -1), -1);
  trees[1].root = add(&trees[1], OP_ASSIGN, tree->node[root->left].kind, 0, t, n);
  /* the outer: ASSIGN(L, t2) */
  trees[2].count = 0, l = inv_make_binary_folded_tree_copy_into(&trees[2], tree, root->left);
  t = add(&trees[2], OP_INDIRECT, tree->node[root->left].kind, 0, add(&trees[2], OP_VARIABLE, tree->node[root->left].kind, INV_TEMPORARY | 2, -1, -1), -1);
  trees[2].root = add(&trees[2], OP_ASSIGN, tree->node[root->left].kind, 0, l, t);
  c[0] = own[0] = 0;
  if ( (node = inv_inst_tree_nodes(tree)) )
    inv_parse_operator_c_expression(node, own, sizeof(own));   /* (the action's own text: the reference) */
  if ( inv_split_compound_assignment_merge(trees, ids, 3) == 1 && (node = inv_inst_tree_nodes(&trees[0]))
       && inv_parse_operator_c_expression(node, c, sizeof(c)) > 0 && own[0] && !strcmp(c, own) && (!wanted_mixed[0] || strstr(c, wanted_mixed)) )
    ++mixed_found;
  else
    ++mixed_wrong, say("WRONG MIXED COMPOUND: not merged back: "), say(c), say(" | the action's own: "), say(own), say("\n");
}

/* split_calls: the blocks' trees (tree_probe.h's reading): the op-assignments' and a return block's exit value.
   O(the blocks' trees) */
extern int __cdecl split_calls_real(int *block) __asm__("FUN_00459663_real");
int __cdecl split_calls_probe(int *block) __asm__("FUN_00459663");
int __cdecl split_calls_probe(int *block)
{
  const unsigned char *b, *a;
  static InvTree tree;
  static char c[512];
  memory_seen = inv_dofunc_return_memory(), memory_register = !returns_void_mr && return_rule_mr ? return_rule_mr->opcode_aux_06 : -1;
  for ( b = (const unsigned char *)block; b; b = *(const unsigned char *const *)b )
  {
    for ( a = *(const unsigned char *const *)(b + 0x10); a; a = *(const unsigned char *const *)a )
      if ( a[0x15] == 1 )
        tree_probe_read(*(const void *const *)(a + 0x18), &tree), check_mixed(&tree);
    if ( b[0x24] == 4 && *(const void *const *)(b + 0x30) && inv_dofunc_return_memory() )
    {
      InvNode *node;
      tree_probe_read(*(const void *const *)(b + 0x30), &tree);
      c[0] = 0;
      if ( tree.root >= 0 && (node = inv_inst_tree_nodes(&tree)) && inv_parse_operator_c_return_value(node, c, sizeof(c)) > 0
           && (!wanted_text[0] || !strcmp(c, wanted_text)) )
        ++texts_found;
      else
      {
        static char row[600];
        inv_inst_tree_text(&tree, tree.root, row, sizeof(row));
        ++texts_wrong, say("WRONG MEMORY RETURN TEXT: "), say(c), say(" | "), say(row), say("\n");
      }
    }
  }
  return split_calls_real(block);
}

/* dofunc: the function's final text (the peepholer's output into a scratch file, then copied on).  O(the function) */
extern char __cdecl dofunc_real(InvType *declarator_type, int storage_class, int (*parse_body)(int)) __asm__("FUN_00445424_real");
char __cdecl dofunc_wrapper(InvType *declarator_type, int storage_class, int (*parse_body)(int)) __asm__("FUN_00445424");
char __cdecl dofunc_wrapper(InvType *declarator_type, int storage_class, int (*parse_body)(int))
{
  const char *path = inv_inst_scratch_path("memory-return.s");
  FILE *real = final_output, *f;
  int n = 0, k;
  char value;
  if ( !real )
    return dofunc_real(declarator_type, storage_class, parse_body);
  final_output = lib_fopen(path, "w");
  value = dofunc_real(declarator_type, storage_class, parse_body);
  lib_fclose(final_output);
  if ( asm_output == final_output )
    asm_output = real;
  final_output = real;
  f = lib_fopen(path, "r");
  while ( f && n < MR_TEXT && lib_fgets(text[n], INV_LINE, f) )
    ++n;
  if ( f )
    lib_fclose(f);
  for ( k = 0; k < n; ++k )
    lib_fputs(text[k], real);
  if ( n )
    check_rows(n);
  return value;
}

/* (the input's expectations.  O(the input)) */
static void read_expectations(const char *path)
{
  static char line[512];
  FILE *f = fopen(path, "r");
  const char *at;
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect return_memory_rows ")) )
      wanted_rows = (int)strtol(at + 27, 0, 10);
    else if ( (at = strstr(line, "@expect return_memory_text ")) )
      snprintf(wanted_text, sizeof(wanted_text), "%.*s", (int)strcspn(at + 27, "\n"), at + 27);
    else if ( (at = strstr(line, "@expect mixed_compound ")) )
      snprintf(wanted_mixed, sizeof(wanted_mixed), "%.*s", (int)strcspn(at + 23, "\n"), at + 23);
  if ( f )
    fclose(f);
  {
    /* (a text up to the comment's end) */
    char *texts[2] = {wanted_text, wanted_mixed}, *end;
    int k;
    for ( k = 0; k < 2; ++k )
      if ( (end = strstr(texts[k], " */")) )
        *end = 0;
  }
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char row[240];
  (void)status, (void)argument;
  snprintf(row, sizeof(row), "memory return: rows %d (%d wrong), texts %d (%d wrong); mixed op-assignments %d (%d wrong)\n", rows_found,
           rows_wrong, texts_found, texts_wrong, mixed_found, mixed_wrong);
  say(row);
  if ( rows_wrong || texts_wrong || mixed_wrong || (wanted_rows >= 0 && rows_found < wanted_rows) || (wanted_text[0] && !texts_found)
       || (wanted_mixed[0] && !mixed_found) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place.  O(the compilation) */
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
