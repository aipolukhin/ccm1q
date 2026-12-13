#include "compiler_abi.h"
extern int __cdecl lib_ftell(FILE *Stream);
extern FILE *asm_output;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char end_drop_region_marker[4];
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern char drop_region_open;
int __cdecl end_drop_region();

int __cdecl end_drop_region()
{
  int position;

  position = lib_ftell(asm_output);
  lib_fputs(end_drop_region_marker, asm_output);
  lib_fputc(10, asm_output);
  drop_region_open = 0;
  return position;
}
