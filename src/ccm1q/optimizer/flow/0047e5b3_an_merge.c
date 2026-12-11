/* 0047e5b3 an_merge (BINARY_PREFIX: strings an_merge - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_an_merge_unknown_action[] __asm__("s_an_merge_-_unknown_action_004ae78c");
int __cdecl an_merge(int start_action) __asm__("FUN_0047e5b3");

int __cdecl an_merge(int start_action)
{
  int result; // eax
  int merge_action; // [esp+10h] [ebp-4h]
  int previous_action; // [esp+1Ch] [ebp+8h]

  merge_action = start_action;
  previous_action = *(_DWORD *)(start_action + 4);
  while ( 2 )
  {
    if ( !previous_action )
      return merge_action;
    switch ( *(_BYTE *)(previous_action + 21) )
    {
      case 1:
      case 2:
      case 3:
        result = merge_action;
        break;
      case 4:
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
      case 0x15:
      case 0x1A:
      case 0x1B:
      case 0x1E:
        result = merge_action;
        break;
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 0x14:
      case 0x17:
      case 0x18:
      case 0x19:
      case 0x1C:
      case 0x1D:
        merge_action = previous_action;
        previous_action = *(_DWORD *)(previous_action + 4);
        continue;
      default:
        ccm_template_error(str_an_merge_unknown_action);
        continue;
    }
    break;
  }
  return result;
}
