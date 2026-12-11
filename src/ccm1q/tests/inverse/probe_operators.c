/* Probe: the parser's operator table DAT_004a6750 (priority, node opcode per token). */
#include "ccm1q_raw.h"
#include "compiler_init.h"
extern signed char operator_table[] __asm__("DAT_004a6750");
extern int lib_printf_raw(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern FILE native_stdout __asm__("DAT_004b60a0");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
#define lib_printf(...) (lib_printf_raw(__VA_ARGS__), lib_fflush(&native_stdout))
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  int t;
  compiler_init(argv[1]);
  for ( t = 0; t < 64; ++t )
    if ( operator_table[2 * t] || operator_table[2 * t + 1] )
      lib_printf("token %d priority %d opcode %d\n", t, operator_table[2 * t], operator_table[2 * t + 1]);
  return 0;
}
