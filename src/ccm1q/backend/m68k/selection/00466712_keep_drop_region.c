/* 00466712 keep_drop_region (READ: rewrites the markers to ".-+"/".--") */
#include "ccm1q_raw.h"
extern int __cdecl lib_ftell(FILE *Stream) __asm__("_ftell");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fseek(FILE *Stream, int Offset, int Origin) __asm__("_fseek");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char ccm1q_ref_004ab8f0[3] __asm__("DAT_004ab8f0");
extern char ccm1q_ref_004ab8f4[3] __asm__("DAT_004ab8f4");
int __cdecl keep_drop_region(int before_position, int after_position) __asm__("FUN_00466712");

int __cdecl keep_drop_region(int before_position, int after_position)
{
  int position; // [esp+Ch] [ebp-4h]

  position = lib_ftell(asm_output);
  lib_fseek(asm_output, before_position, 0);
  lib_fputs(ccm1q_ref_004ab8f0, asm_output);
  lib_fseek(asm_output, after_position, 0);
  lib_fputs(ccm1q_ref_004ab8f4, asm_output);
  return lib_fseek(asm_output, position, 0);
}
