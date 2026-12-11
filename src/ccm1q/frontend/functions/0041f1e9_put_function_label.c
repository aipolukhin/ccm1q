/* 0041f1e9 put_function_label (READ: the label line (put_label_line) and with the flag the ".STK +2" text (dofunc)) */
#include "ccm1q_raw.h"
extern int __cdecl put_label_line(char *Buffer) __asm__("FUN_00454bfc");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char str_stk_2[] __asm__("s_.STK_+2_004a448c");
extern FILE *asm_output __asm__("DAT_004a26c0");
int __cdecl put_function_label(char *Buffer, int emit_stack_adjustment) __asm__("FUN_0041f1e9");

int __cdecl put_function_label(char *Buffer, int emit_stack_adjustment)
{
  int result; // eax

  result = put_label_line(Buffer);
  if ( emit_stack_adjustment )
    return lib_fputs(str_stk_2, asm_output);
  return result;
}
