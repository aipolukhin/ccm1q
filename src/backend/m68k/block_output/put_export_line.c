#include "compiler_abi.h"
#include "assembly_output.h"
#include "driver_streams.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char *export_directive;
void put_export_line(const char *export_name)
{
  lib_fputs(export_directive, asm_output);
  put_label_line(export_name);
}
