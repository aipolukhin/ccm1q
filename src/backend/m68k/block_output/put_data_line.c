#include "compiler_abi.h"
extern int put_data_directive(int);
extern int lib_fputs(const char *Buffer, FILE *Stream);
extern FILE *asm_output;
extern int lib_fputc(int Character, FILE *Stream);
int put_data_line(char *data_text, int data_size)
{
  put_data_directive(data_size);
  lib_fputs(data_text, asm_output);
  return lib_fputc(10, asm_output);
}
