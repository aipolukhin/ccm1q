/* Diagnostic typed-tree trace of promotions on known C; never recovery input.
 * Usage: test_type_cleanliness_trace OPTIONS INPUT.
 * parse_postfix_expression 0043e553, backend_convert_expression_type 00489c3c
 * and codexp 00421c63 expose the distinct load widths of direct byte casts
 * and byte casts through int. Builder output is diagnostic only. */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "tree_probe.h"
extern int named_sds_main(int, const char **, const char **) __asm__("named_sds_main");
extern int current_function_symbol __asm__("DAT_004bd6a8");
int write(int, const void *, unsigned int);
char *getenv(const char *);

/* A builder's exact before/after trees, in return order; O(nodes + text), O(text). */
void tree_probe_seen(const char *address, const InvTree *before, const InvTree *after)
{
  char text[2400], head[160];
  int k;
  snprintf(head, sizeof(head), "TRACE %s %s\n", address, current_function_symbol ? (const char *)(current_function_symbol + 48) : "-");
  write(1, head, strlen(head));
  for ( k = 0; k < 2; ++k )
  {
    const InvTree *t = k ? after : before;
    if ( t->root < 0 )
      continue;
    inv_inst_tree_text(t, t->root, text, sizeof(text));
    write(1, k ? "AFTER " : "BEFORE ", k ? 6 : 7), write(1, text, strlen(text)), write(1, "\n", 1);
    for ( int j = 0; j < t->count; ++j )
    {
      const InvTreeNode *n = &t->node[j];
      snprintf(head, sizeof(head), "NODE %d op=%d kind=%x flags=%x class=%x left=%d right=%d\n", j, n->opcode, n->kind, n->flags, n->converted, n->left, n->right);
      write(1, head, strlen(head));
    }
  }
}
PROBE_TREES("0043e553", __asm__("FUN_0043e553"), __asm__("FUN_0043e553_real"),
            SdsTypeHeaderCandidate *, postfix, (int flags, unsigned char *pending, int scope), (flags, pending, scope), 0, result_)
PROBE_TREES("00489c15", __asm__("FUN_00489c15"), __asm__("FUN_00489c15_real"),
            SdsNodeCandidate *, address, (SdsNodeCandidate *node, SdsTypeHeaderCandidate *type), (node, type), node, result_)
PROBE_TREES("0048b806", __asm__("FUN_0048b806"), __asm__("FUN_0048b806_real"),
            int, indirect, (unsigned char *node), (node), node, result_)
PROBE_TREES("0040c4c5", __asm__("FUN_0040c4c5"), __asm__("FUN_0040c4c5_real"),
            SdsNodeCandidate *, argument, (SdsNodeCandidate *node, int *bytes, void **formal, int *ordinal),
            (node, bytes, formal, ordinal), node, result_)

PROBE_TREES("0040c91a", __asm__("FUN_0040c91a"), __asm__("FUN_0040c91a_real"),
            SdsNodeCandidate *, binary, (int op, SdsNodeCandidate *a, SdsNodeCandidate *b), (op, a, b), a, result_)
PROBE_TREES("0040f033", __asm__("FUN_0040f033"), __asm__("FUN_0040f033_real"),
            SdsNodeCandidate *, assignment, (int op, SdsNodeCandidate *a, SdsNodeCandidate *b), (op, a, b), a, result_)

PROBE_TREES("00489c3c", __asm__("FUN_00489c3c"), __asm__("FUN_00489c3c_real"),
            SdsNodeCandidate *, convert, (SdsNodeCandidate *node, SdsTypeHeaderCandidate *type), (node, type), node, result_)

extern void codegen_real(int rule, SdsNodeCandidate *node) __asm__("FUN_00421c63_real");
/* codexp is void: inspect its input before crunch. O(nodes), O(nodes). */
void codegen_probe(int rule, SdsNodeCandidate *node) __asm__("FUN_00421c63");
void codegen_probe(int rule, SdsNodeCandidate *node)
{
  InvTree before, empty;
  tree_probe_read(node, &before);
  empty.count = 0, empty.root = -1;
  tree_probe_seen("00421c63", &before, &empty);
  codegen_real(rule, node);
}

/* Invoke the unchanged compiler on a known input; O(compilation), O(compiler). */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  inv_inst_tree_of_node_keep_flag4 = 1;
  if ( getenv("INV_BUILD_ONLY") )
    return 0;
  if ( argc < 3 )
    return 2;
  compile[0] = "cc68000", compile[1] = argv[1], compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
