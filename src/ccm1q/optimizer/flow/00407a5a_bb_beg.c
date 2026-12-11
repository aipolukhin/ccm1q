/* 00407a5a bb_beg (BINARY_TAG: string bb_beg) */
#include "ccm1q_raw.h"
extern int new_block() __asm__("FUN_004079d5");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_beg[] __asm__("s_bb_beg_004a1790");
extern int current_block __asm__("DAT_004bd66c");
int bb_beg() __asm__("FUN_00407a5a");

int bb_beg()
{
  _DWORD *successor_block; // [esp+10h] [ebp-4h]

  if ( (*(_BYTE *)(current_block + 4) & 8) != 0 )
  {
    successor_block = (_DWORD *)new_block();
    switch ( *(_BYTE *)(current_block + 36) )
    {
      case 0:
        ccm_template_error(str_bb_beg);
        break;
      case 1:
      case 3:
        successor_block[1] = 2;
        break;
      default:
        break;
    }
    *successor_block = *(_DWORD *)current_block;
    *(_DWORD *)current_block = successor_block;
    current_block = (int)successor_block;
  }
  return current_block;
}
