/* 00466670 begin_drop_region (READ: writes ".++" (dropped by peep unless neutralised)) */
#include "ccm1q_raw.h"
extern int __cdecl lib_ftell(FILE *Stream) __asm__("_ftell");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char ccm1q_ref_004ab8e8[4] __asm__("DAT_004ab8e8");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern char drop_region_open __asm__("DAT_004bd4bc");
int __cdecl begin_drop_region() __asm__("FUN_00466670");

int __cdecl begin_drop_region()
{
  int position; // [esp+Ch] [ebp-4h]

  position = lib_ftell(asm_output);
  lib_fputs(ccm1q_ref_004ab8e8, asm_output);
  lib_fputc(10, asm_output);
  drop_region_open = 1;
  return position;
}
