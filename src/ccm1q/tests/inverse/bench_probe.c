/* Benchmark: time of one forward check (fork + inst + file) on a simple tree. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
int clock_gettime(int clock, void *spec);
static double now(void)
{
  int t[2];
  clock_gettime(1, t);
  return t[0] + t[1] * 1e-9;
}
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  static char lines[16][INV_LINE];
  InvTree t;
  int a, b, k, n = 0;
  double t0;
  compiler_init(argv[1]);
  t.count = 0;
  a = inv_inst_tree_add(&t, 10, 4, 2, -1, -1);
  b = inv_inst_tree_add(&t, 8, 4, 5, -1, -1);
  t.root = inv_inst_tree_add(&t, 51, 4, 0, a, b);
  t0 = now();
  for ( k = 0; k < 200; ++k )
    n += inv_inst_emit(&t, lines, 16);
  lib_printf("200 probes: %.3f s (%d lines)\n", now() - t0, n);
  return 0;
}
