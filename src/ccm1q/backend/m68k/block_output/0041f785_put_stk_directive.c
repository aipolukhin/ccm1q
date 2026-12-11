/* 0041f785 put_stk_directive (READ: writes "!\t.STK\t_999" raw lines) */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_stk_999[] __asm__("s_!_.STK__999_=_004a457c");
extern int stack_directive_emitted __asm__("DAT_004bd6b8");
int put_stk_directive() __asm__("FUN_0041f785");

int put_stk_directive()
{
  int result; // eax

  result = lib_fprintf(asm_output, str_stk_999);
  stack_directive_emitted = 1;
  return result;
}
