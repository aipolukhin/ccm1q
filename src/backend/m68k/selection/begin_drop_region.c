#include "compiler_abi.h"
#include "driver_streams.h"

int lib_ftell(FILE *Stream);
int lib_fputs(const char *Buffer, FILE *Stream);
extern char begin_drop_region_marker[4];
int lib_fputc(int Character, FILE *Stream);
extern char drop_region_open;
int begin_drop_region(void)
{
  int position;

  position = lib_ftell(asm_output);
  lib_fputs(begin_drop_region_marker, asm_output);
  lib_fputc(10, asm_output);
  drop_region_open = 1;
  return position;
}
