/* Round trip of instruction selection (inst) and inv_inst.

   Random one-node trees (assignments and in-place operators, push, test, unary in-place
   operators) over register, constant, (An), d(An) and absolute operands, typed
   char/short/int signed/unsigned, go through the linked inst; inv_inst must return
   only trees that print the same lines (checked again here) and the original tree must
   be among them. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
extern int lib_printf_raw(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern FILE native_stdout __asm__("DAT_004b60a0");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
#define lib_printf(...) (lib_printf_raw(__VA_ARGS__), lib_fflush(&native_stdout))

static unsigned int seed = 777;
static unsigned int next(void)
{
  seed = seed * 1103515245u + 12345u;
  return seed >> 8;
}

static const int binary_ops[] = {51, 52, 53, 54, 67, 68, 69, 70, 71};
static const int unary_ops[] = {28, 29, 33, 34};

static int random_constant(void)
{
  switch ( next() % 5 )
  {
    case 0: return (int)(next() % 9);
    case 1: return (int)(next() % 128) - 64;
    case 2: return (int)(next() % 70000);
    case 3: return -(int)(next() % 40000);
    default: return (int)(next() % 32);
  }
}

static int operand(InvTree *t, int kind, int memory_only, int allow_constant)
{
  unsigned int k = next() % (allow_constant ? 6 : 4);
  int r, c, s;
  if ( memory_only && k == 0 )
    k = 1;
  switch ( k )
  {
    case 0:
      return inv_inst_tree_add(t, 10, kind, (int)(next() % 8), -1, -1);
    case 1:
      r = inv_inst_tree_add(t, 10, 4, 8 + (int)(next() % 6), -1, -1);
      return inv_inst_tree_add(t, 19, kind, 0, r, -1);
    case 2:
      r = inv_inst_tree_add(t, 10, 4, 8 + (int)(next() % 6), -1, -1);
      c = inv_inst_tree_add(t, 8, 4, (int)(next() % 200) - 100, -1, -1);
      s = inv_inst_tree_add(t, 72, 4, 0, r, c);
      return inv_inst_tree_add(t, 19, kind, 0, s, -1);
    case 3:
      c = inv_inst_tree_add(t, 8, 4, 0x200000 + (int)(next() % 0x10000), -1, -1);
      return inv_inst_tree_add(t, 19, kind, 0, c, -1);
    default:
      return inv_inst_tree_add(t, 8, kind, random_constant(), -1, -1);
  }
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  static InvTree original, found[64];
  static char lines[16][INV_LINE], again[16][INV_LINE];
  int cases = 3000, c, k, n, m, emitted = 0, rejected = 0, unsound = 0, missing = 0, ambiguous = 0, per_op[100], miss_op[100];
  char text[1024];
  compiler_init(argv[1]);
  if ( argc > 2 )
    for ( cases = 0, k = 0; argv[2][k]; ++k )
      cases = cases * 10 + argv[2][k] - '0';
  for ( k = 0; k < 100; ++k )
    per_op[k] = miss_op[k] = 0;
  for ( c = 0; c < cases; ++c )
  {
    int kinds[] = {2, 3, 4, 0x22, 0x23, 0x24};
    int kind = kinds[next() % 6], op, l, r = -1;
    original.count = 0;
    if ( next() % 4 )
    {
      op = binary_ops[next() % 9];
      l = operand(&original, kind, 0, 0);
      r = operand(&original, kind, 0, 1);
    }
    else
    {
      op = unary_ops[next() % 4];
      l = operand(&original, kind, 0, op == 33 || op == 34);
    }
    original.root = inv_inst_tree_add(&original, op, kind, 0, l, r);
    if ( argc > 3 )
    {
      inv_inst_tree_text(&original, original.root, text, sizeof(text));
      lib_printf("case %d %s\n", c, text);
    }
    n = inv_inst_emit(&original, lines, 16);
    if ( n <= 0 || n > 16 )
    {
      ++rejected;
      continue;
    }
    ++emitted;
    ++per_op[op];
    m = inv_inst(lines, n, found, 64);
    ambiguous += m > 1;
    for ( k = 0; k < m; ++k )
    {
      int e = inv_inst_emit(&found[k], again, 16), i, j, same = e == n;
      for ( i = 0; same && i < n; ++i )
        for ( j = 0; lines[i][j] || again[i][j]; ++j )
          if ( lines[i][j] != again[i][j] )
            same = 0;
      if ( !same )
        ++unsound;
    }
    for ( k = 0; k < m && !inv_inst_tree_equal(&found[k], found[k].root, &original, original.root); ++k )
      ;
    if ( k == m )
    {
      ++missing;
      ++miss_op[op];
      if ( missing <= 12 )
      {
        inv_inst_tree_text(&original, original.root, text, sizeof(text));
        lib_printf("MISSING %s (%d candidates):\n", text, m);
        for ( k = 0; k < n; ++k )
          lib_printf("  %s", lines[k]);
      }
    }
  }
  for ( k = 0; k < 100; ++k )
    if ( per_op[k] )
      lib_printf("  opcode %d: %d trees, %d not recovered\n", k, per_op[k], miss_op[k]);
  lib_printf("test_inst: %d cases, %d emitted (%d rejected by the compiler), %d unsound, %d not recovered, %d ambiguous\n",
             cases, emitted, rejected, unsound, missing, ambiguous);
  return unsound != 0 || missing != 0;
}
