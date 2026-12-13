#include "compiler_abi.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char *export_directive;
extern FILE *asm_output;
int put_label_line(char *Buffer);
int put_export_line(char *export_name)
{
  lib_fputs(export_directive, asm_output);
  return put_label_line(export_name);
}
