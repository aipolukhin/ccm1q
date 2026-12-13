#include "compiler_abi.h"
extern int __cdecl lib_ftell(FILE *Stream);
extern FILE *asm_output;
extern int __cdecl lib_fseek(FILE *Stream, int Offset, int Origin);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char keep_drop_region_marker[3];
extern char keep_nested_drop_region_marker[3];
int __cdecl keep_drop_region(int before_position, int after_position);

int __cdecl keep_drop_region(int before_position, int after_position)
{
  int position;

  position = lib_ftell(asm_output);
  lib_fseek(asm_output, before_position, 0);
  lib_fputs(keep_drop_region_marker, asm_output);
  lib_fseek(asm_output, after_position, 0);
  lib_fputs(keep_nested_drop_region_marker, asm_output);
  return lib_fseek(asm_output, position, 0);
}
