/* inv_gen_to_tree's floating kinds on the real statements of a compilation (the generating direction, Phase 12 task 12).

   The truth: the tree codexp 00421c63 receives (inv_inst_tree_of_node with exact types: float 6, double 7), built by
   make_binary_converted 0040c8a4 (both operands of a floating operation converted to the wider type, a constant folded
   to its words by backend_convert_expression_type 00489c3c).  The wrapper prints the statement in a child process (as
   test_real_codexp.c does), takes its lines as the input adapter gives SDS debug records's code (a const section's label a
   constant address, its DC.L words the core's DATA rows: inv_gen_literals_set), generates them (inv_codexp_generate)
   and reads each preimage as a tree of kinds (inv_gen_to_tree).  The floating nodes (operations 72-75 and constants of
   kind 6 or 7) in preorder are the signature: a statement with floating nodes whose truth's operations' signature some
   preimage has (the same operations) must have the truth's kinds in one of them; a preimage of the truth's operations
   with other kinds only is wrong (exit 1).  Others are counted (a statement of more than 32 lines too).
   Usage: test_real_float_kinds OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl codexp_real(void *rule, InvNode *node) __asm__("FUN_00421c63_real");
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
char *getenv(const char *name);

#define FK_LINES 64
#define FK_LITERALS 64
#define FK_SIGNATURE 32
static int statements, floating, shaped, matched, wrong, unread, long_ones;
static InvGenTree trees[INV_GEN_TREES];

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* a tree's floating nodes in preorder: opcode and kind (kinds 0: the opcodes alone).  The count.  O(nodes) */
static int signature(const InvTree *t, int i, int kinds, int *out, int n)
{
  const InvTreeNode *x;
  if ( i < 0 || n >= FK_SIGNATURE )
    return n;
  x = &t->node[i];
  if ( (x->kind == 6 || x->kind == 7) && ((x->opcode >= 72 && x->opcode <= 75) || x->opcode == 8) )
    out[n++] = x->opcode * 16 + (kinds ? x->kind : 0);
  n = signature(t, x->left, kinds, out, n);
  return signature(t, x->right, kinds, out, n);
}

/* the statement's lines as SDS debug records's: a const section's labels constant addresses (their DC.L words the literals'
   table), the code lines alone.  The count.  O(lines x labels) */
static int adapted(char (*lines)[INV_LINE], int n, char (*out)[INV_LINE], InvGenLiteral *literal, int *literals)
{
  static char names[FK_LITERALS][32];
  int k, m = 0, section = 0, q;
  *literals = 0;
  for ( k = 0; k < n; ++k )
  {
    const char *l = lines[k];
    unsigned int words[2] = {0, 0};
    if ( strstr(l, "\tSECTION\t") )
    {
      section = strstr(l, "\tSECTION\tconst") != 0;
      continue;
    }
    if ( section && l[0] == '_' && *literals < FK_LITERALS )
    {
      snprintf(names[*literals], 32, "%.*s", (int)strcspn(l, "\t\n"), l);
      literal[*literals].address = 0x10000u + 8u * (unsigned int)*literals, literal[*literals].words[0] = literal[*literals].words[1] = 0;
      ++*literals;
      continue;
    }
    if ( section && *literals && sscanf(l, "\tDC.L\t%i,%i", (int *)&words[0], (int *)&words[1]) >= 1 )
    {
      literal[*literals - 1].words[0] = words[0], literal[*literals - 1].words[1] = words[1];
      continue;
    }
    if ( section || l[0] != '\t' || l[strspn(l, "\t")] == '.' || m >= FK_LINES )
      continue;
    snprintf(out[m], INV_LINE, "%.*s", (int)strcspn(l, "\n"), l);
    for ( q = 0; q < *literals; ++q )
    {
      char *at = strstr(out[m], names[q]);
      unsigned int length = (unsigned int)strlen(names[q]);
      if ( at && !(at[length] >= '0' && at[length] <= '9') )
      {
        char rest[INV_LINE];
        snprintf(rest, sizeof(rest), "%s", at + length);
        snprintf(at, (unsigned int)(INV_LINE - (at - out[m])), "0x%X%s", literal[q].address, rest);
      }
    }
    ++m;
  }
  return m;
}

/* codexp: the truth before the call, the lines from a child's call, the preimages' kinds.  O(the statement's
   generation) */
int __cdecl codexp_wrapper(void *rule, InvNode *node) __asm__("FUN_00421c63");
int __cdecl codexp_wrapper(void *rule, InvNode *node)
{
  static char line[INV_LINE + 8], lines[FK_LINES][INV_LINE], code[FK_LINES][INV_LINE], row[2 * INV_LINE];
  static InvTree truth, kinds;
  static InvGenLiteral literal[FK_LITERALS];
  int root = -1, reason = 0, n = 0, m, literals, g, j, total, want[FK_SIGNATURE], shape_of[FK_SIGNATURE], wn, ws, got[FK_SIGNATURE], gn, shape = 0, same = 0;
  FILE *capture;
  InvGenState state;
  ++statements;
  truth.count = 0;
  inv_inst_tree_of_node_exact_types = 1;
  if ( rule || !node || !inv_inst_tree_of_node(node, &truth, &root, &reason) )
    return codexp_real(rule, node);
  truth.root = root;
  if ( !(wn = signature(&truth, root, 1, want, 0)) )
    return codexp_real(rule, node);
  ++floating;
  {
    const char *path = inv_inst_scratch_path("float-kinds.s");
    int pid = fork(), status = -1;
    if ( pid == 0 )
    {
      inv_inst_child_begin();
      asm_output = lib_fopen(path, "w");
      codexp_real(rule, node);
      lib_fclose(asm_output);
      _exit(0);
    }
    waitpid(pid, &status, 0);
    if ( status )
      return ++unread, codexp_real(rule, node);
  }
  capture = lib_fopen(inv_inst_scratch_path("float-kinds.s"), "r");
  while ( capture && n < FK_LINES && lib_fgets(line, sizeof(line), capture) )
    if ( line[0] != '\n' )
      snprintf(lines[n], INV_LINE, "%s", line), inv_lines_register_names(lines[n]), ++n;
  if ( capture )
    lib_fclose(capture);
  m = adapted(lines, n, code, literal, &literals);
  if ( m > 32 )
    return ++long_ones, codexp_real(rule, node);   /* (a statement of more lines: inv_codexp_generate faults on one of 52 helper lines, base-c1-164; open) */
  inv_gen_literals_set(literal, literals);   /* (ascending addresses already) */
  memset(&state, 0, sizeof(state)), state.wanted = -1;
  if ( getenv("FK_TRACE") )
  {
    /* (diagnostics: the statement before its generation) */
    int k;
    snprintf(row, sizeof(row), "STATEMENT %d (%d lines)\n", statements, m), say(row);
    for ( k = 0; k < m; ++k )
      say("    "), say(code[k]), say("\n");
  }
  g = m ? inv_codexp_generate(code, m, -1, &state, trees, INV_GEN_TREES, &total) : 0;
  if ( getenv("FK_TRACE") )
    snprintf(row, sizeof(row), "GENERATED %d\n", g), say(row);
  ws = signature(&truth, root, 0, shape_of, 0) == wn;
  for ( j = 0; j < g && ws; ++j )
  {
    int s, equal = 1;
    kinds.count = 0;
    if ( (kinds.root = inv_gen_to_tree(&trees[j], trees[j].root, &kinds)) < 0 )
      continue;
    if ( (gn = signature(&kinds, kinds.root, 0, got, 0)) != wn )
      continue;
    for ( s = 0; s < wn && equal; ++s )
      equal = got[s] == shape_of[s];
    if ( !equal )
      continue;
    shape = 1;
    signature(&kinds, kinds.root, 1, got, 0);
    for ( s = 0, equal = 1; s < wn && equal; ++s )
      equal = got[s] == want[s];
    same |= equal;
  }
  inv_gen_literals_set(0, 0);
  shaped += shape, matched += shape && same;
  if ( shape && !same )
  {
    int k;
    ++wrong;
    inv_inst_tree_text(&truth, root, row, sizeof(row) - 2);
    say("WRONG KINDS: truth "), say(row), say("\n");
    for ( k = 0; k < m; ++k )
      say("    "), say(code[k]), say("\n");
    for ( j = 0; j < g && j < 8; ++j )
    {
      /* (the first preimages and their kinds) */
      inv_gen_tree_text(&trees[j], trees[j].root, row, sizeof(row) - 2), say("  preimage "), say(row), say("\n");
      kinds.count = 0;
      if ( (kinds.root = inv_gen_to_tree(&trees[j], trees[j].root, &kinds)) >= 0 )
        inv_inst_tree_text(&kinds, kinds.root, row, sizeof(row) - 2), say("    kinds "), say(row), say("\n");
    }
  }
  return codexp_real(rule, node);
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[240];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "float kinds: %d statements, %d floating, %d unread, %d longer than 32 lines, %d of the truth's operations, %d of its kinds, %d wrong\n",
           statements, floating, unread, long_ones, shaped, matched, wrong);
  say(text);
  if ( wrong )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrapper in place.  O(the compilation) */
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
