/* 004833eb peep_put_label_field (READ: prints up to the first tab) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char peep_label_dangling __asm__("DAT_004bc462");
BOOL __cdecl peep_put_label_field(_BYTE *line) __asm__("FUN_004833eb");

BOOL __cdecl peep_put_label_field(_BYTE *line)
{
  _BYTE *cursor; // [esp+Ch] [ebp-4h]

  if ( peep_label_dangling )
  {
    lib_fputc(10, asm_output);
    peep_label_dangling = 0;
  }
  for ( cursor = line; *cursor != 9; ++cursor )
    lib_fputc((char)*cursor, asm_output);
  return *line && *line != 9;
}
