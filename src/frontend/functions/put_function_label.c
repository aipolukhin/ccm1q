#include "compiler_abi.h"
#include "assembly_output.h"
#include "driver_streams.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char str_stk_2[];
void put_function_label(const char *name, int emit_stack_adjustment)
{
  put_label_line(name);
  if (emit_stack_adjustment)
    lib_fputs(str_stk_2, asm_output);
}
