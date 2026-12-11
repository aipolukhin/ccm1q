/* Round trip of statement code generation (codexp) and inv_codexp.

   Random statements: register or memory destination, =, +=, -=, &=, |=, ^= of an
   expression tree (depth up to 2: + - * & | ^ over variable registers D2-D7, constants,
   (An), d(An)), int or short; the linked codexp prints them (registers that are leaves
   are allocated variables); inv_codexp must return only statements that print the same
   lines and the original must be among them. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
extern int lib_printf_raw(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern FILE native_stdout __asm__("DAT_004b60a0");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
#define lib_printf(...) (lib_printf_raw(__VA_ARGS__), lib_fflush(&native_stdout))

int clock_gettime(int clock, void *spec);
static double now(void)
{
  int t[2];
  clock_gettime(1, t);
  return t[0] + t[1] * 1e-9;
}

static unsigned int seed = 99;
static unsigned int next(void)
{
  seed = seed * 1103515245u + 12345u;
  return seed >> 8;
}

static int leaf(InvTree *t, int kind)
{
  int r, c, s;
  switch ( next() % 5 )
  {
    case 0:
    case 1:
      return inv_inst_tree_add(t, 10, kind, 2 + (int)(next() % 6), -1, -1);
    case 2:
      return inv_inst_tree_add(t, 8, kind, (int)(next() % 300) - 50, -1, -1);
    case 3:
      r = inv_inst_tree_add(t, 10, 4, 10 + (int)(next() % 4), -1, -1);
      return inv_inst_tree_add(t, 19, kind, 0, r, -1);
    default:
      r = inv_inst_tree_add(t, 10, 4, 10 + (int)(next() % 4), -1, -1);
      c = inv_inst_tree_add(t, 8, 4, 2 * (int)(next() % 40), -1, -1);
      s = inv_inst_tree_add(t, 72, 4, 0, r, c);
      return inv_inst_tree_add(t, 19, kind, 0, s, -1);
  }
}

static int expression(InvTree *t, int kind, int depth)
{
  static const int ops[] = {72, 73, 74, 83, 84, 85};
  int l, r;
  if ( !depth || next() % 3 == 0 )
    return leaf(t, kind);
  l = expression(t, kind, depth - 1);
  r = expression(t, kind, depth - 1);
  return inv_inst_tree_add(t, ops[next() % 6], kind, 0, l, r);
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  static InvTree original, found[64];
  static char lines[32][INV_LINE], again[32][INV_LINE];
  static const int statement_ops[] = {51, 51, 52, 53, 69, 70, 71};
  int cases = 200, c, k, n, m, emitted = 0, rejected = 0, unsound = 0, missing = 0, ambiguous = 0;
  char text[2048];
  compiler_init(argv[1]);
  if ( argc > 2 )
    for ( cases = 0, k = 0; argv[2][k]; ++k )
      cases = cases * 10 + argv[2][k] - '0';
  for ( c = 0; c < cases; ++c )
  {
    int kind = next() % 4 ? 4 : 3, op = statement_ops[next() % 7], d, v;
    original.count = 0;
    if ( next() % 2 )
      d = inv_inst_tree_add(&original, 10, kind, 2 + (int)(next() % 6), -1, -1);
    else
    {
      int r = inv_inst_tree_add(&original, 10, 4, 10 + (int)(next() % 4), -1, -1);
      d = inv_inst_tree_add(&original, 19, kind, 0, r, -1);
    }
    v = expression(&original, kind, 2);
    original.root = inv_inst_tree_add(&original, op, kind, 0, d, v);
    if ( original.root < 0 )
      continue;
    n = inv_codexp_emit(&original, lines, 32);
    if ( n <= 0 || n > 32 )
    {
      ++rejected;
      continue;
    }
    ++emitted;
    {
      extern int inv_probes, inv_probe_timeouts;
      int before = inv_probes, timeouts = inv_probe_timeouts;
      double t0 = now();
      m = inv_codexp(lines, n, found, 64);
      if ( argc > 3 )
        lib_printf("case %d: %d lines, %d candidates, %d probes, %d timeouts, %.2f s\n", c, n, m, inv_probes - before,
                   inv_probe_timeouts - timeouts, now() - t0);
    }
    ambiguous += m > 1;
    for ( k = 0; k < m; ++k )
    {
      int e = inv_codexp_emit(&found[k], again, 32), i, j, same = e == n;
      for ( i = 0; same && i < n; ++i )
        for ( j = 0; lines[i][j] || again[i][j]; ++j )
          if ( lines[i][j] != again[i][j] )
            same = 0;
      unsound += !same;
    }
    for ( k = 0; k < m && !inv_inst_tree_equal(&found[k], found[k].root, &original, original.root); ++k )
      ;
    if ( k == m )
    {
      ++missing;
      if ( missing <= 10 )
      {
        inv_inst_tree_text(&original, original.root, text, sizeof(text));
        lib_printf("MISSING %s (%d candidates):\n", text, m);
        for ( k = 0; k < n; ++k )
          lib_printf("  %s", lines[k]);
        for ( k = 0; k < m && k < 3; ++k )
        {
          inv_inst_tree_text(&found[k], found[k].root, text, sizeof(text));
          lib_printf("  candidate %s\n", text);
        }
      }
    }
  }
  {
    extern int inv_probes;
    lib_printf("forward checks: %d\n", inv_probes);
  }
  lib_printf("test_codexp: %d cases, %d emitted (%d rejected by the compiler), %d unsound, %d not recovered, %d ambiguous\n",
             cases, emitted, rejected, unsound, missing, ambiguous);
  return unsound != 0 || missing != 0;
}
