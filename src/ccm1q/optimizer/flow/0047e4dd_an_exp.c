/* 0047e4dd an_exp (BINARY_PREFIX: strings an_exp - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_an_exp_unknown_action[] __asm__("s_an_exp_-_unknown_action_004ae774");
int __cdecl an_exp(int start_action) __asm__("FUN_0047e4dd");

int __cdecl an_exp(int start_action)
{
  int result; // eax
  int previous_action; // [esp+18h] [ebp+8h]

  previous_action = *(_DWORD *)(start_action + 4);
  while ( 2 )
  {
    if ( !previous_action )
      return 0;
    switch ( *(_BYTE *)(previous_action + 21) )
    {
      case 1:
      case 2:
      case 3:
      case 0x1A:
      case 0x1B:
        result = previous_action;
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
      case 0x1E:
        result = 0;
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
        previous_action = *(_DWORD *)(previous_action + 4);
        continue;
      default:
        ccm_template_error(str_an_exp_unknown_action);
        continue;
    }
    break;
  }
  return result;
}
