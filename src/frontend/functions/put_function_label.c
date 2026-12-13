#include "compiler_abi.h"
extern int put_label_line(char *Buffer);
extern int lib_fputs(const char *Buffer, FILE *Stream);
extern char str_stk_2[];
extern FILE *asm_output;
int put_function_label(char *Buffer, int emit_stack_adjustment)
{
  int result;

  result = put_label_line(Buffer);
  if ( emit_stack_adjustment )
    return lib_fputs(str_stk_2, asm_output);
  return result;
}
