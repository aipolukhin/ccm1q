/* Diagnostic call/typed-tree trace on known C only; never a recovery input.
 * Usage: test_clean_pointer_trace OPTIONS INPUT.
 * parse_postfix_expression 0043e553's cast/subscript/member construction and
 * the three builders it calls, before any cleanliness rule is changed. */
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

/* Invoke the unchanged compiler on a known input; O(compilation), O(compiler). */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  if ( getenv("INV_BUILD_ONLY") )
    return 0;
  if ( argc < 3 )
    return 2;
  compile[0] = "cc68000", compile[1] = argv[1], compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
