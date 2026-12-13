#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bbc_hascode_unknown_action[];
int __cdecl bbc_hascode(int block);

int __cdecl bbc_hascode(int block)
{
  int *action;
  int has_code;

  has_code = 0;
  for ( action = *(int **)(block + 16); !has_code && action; action = (int *)*action )
  {
    switch ( *((unsigned char *)action + 21) )
    {
      case 1:
      case 2:
      case 3:
      case 4:
      case 0x15:
        has_code = 1;
        break;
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
      case 0x17:
      case 0x18:
      case 0x19:
      case 0x1A:
      case 0x1B:
      case 0x1C:
      case 0x1D:
      case 0x1E:
        continue;
      default:
        ccm_template_error(str_bbc_hascode_unknown_action);
        break;
    }
  }
  if ( has_code )
    *(unsigned int *)(block + 4) |= 0x10u;
  else
    *(unsigned int *)(block + 4) &= ~0x10u;
  return has_code;
}
