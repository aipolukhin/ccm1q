/* 0040a83e remove_code (READ: the block's code actions (1-3, 0x1a-0x1d) from a2 (or its head) unlinked, its exit 0 and target 0, bbc_hascode) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl unlink_action(int a1, int *a2) __asm__("FUN_0040a7de");
extern int __cdecl clear_use_list(int) __asm__("FUN_00461c24");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_unknown_action_2[] __asm__("s_unknown_action_-_2_004a1964");
extern int __cdecl bbc_hascode(int a1) __asm__("FUN_0040a4e6");
int __cdecl remove_code(int block, int action) __asm__("FUN_0040a83e");

int __cdecl remove_code(int block, int action)
{
  int record; // [esp+10h] [ebp-Ch]
  int next_action; // [esp+18h] [ebp-4h]

  if ( (*(_BYTE *)(block + 4) & 0x10) != 0 )
  {
    if ( !action )
      action = *(_DWORD *)(block + 16);
    while ( action )
    {
      switch ( *(_BYTE *)(action + 21) )
      {
        case 1:
        case 2:
        case 3:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
          next_action = *(_DWORD *)action;
          unlink_action(block, (int *)action);
          record = *(_DWORD *)(action + 12);
          if ( record )
            clear_use_list(record);
          action = next_action;
          break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1E:
          action = *(_DWORD *)action;
          break;
        default:
          ccm_template_error(str_unknown_action_2);
          break;
      }
    }
  }
  *(_BYTE *)(block + 36) = 0;
  *(_DWORD *)(block + 40) = 0;
  return bbc_hascode(block);
}
