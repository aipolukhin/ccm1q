#include "compiler_abi.h"
#include "driver_streams.h"

int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_stk_999[];
extern int stack_directive_emitted;
int put_stk_directive(void)
{
  int result;

  result = lib_fprintf(asm_output, str_stk_999);
  stack_directive_emitted = 1;
  return result;
}
