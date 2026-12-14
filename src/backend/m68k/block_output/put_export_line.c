#include "compiler_abi.h"
#include "driver_streams.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char *export_directive;
int put_label_line(char *Buffer);
int put_export_line(char *export_name)
{
  lib_fputs(export_directive, asm_output);
  return put_label_line(export_name);
}
