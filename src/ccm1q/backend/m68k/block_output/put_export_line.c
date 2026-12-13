#include "compiler_abi.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char *export_directive;
extern FILE *asm_output;
extern int __cdecl put_label_line(char *Buffer);
int __cdecl put_export_line(char *export_name);

int __cdecl put_export_line(char *export_name)
{
  lib_fputs(export_directive, asm_output);
  return put_label_line(export_name);
}
