#include "compiler_abi.h"
extern unsigned int *__cdecl unlink_action(int, int *);
extern int __cdecl clear_use_list(int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_unknown_action_2[];
extern int __cdecl bbc_hascode(int);
int __cdecl remove_code(int block, int action);

int __cdecl remove_code(int block, int action)
{
  int record;
  int next_action;

  if ( (*(unsigned char *)(block + 4) & 0x10) != 0 )
  {
    if ( !action )
      action = *(unsigned int *)(block + 16);
    while ( action )
    {
      switch ( *(unsigned char *)(action + 21) )
      {
        case 1:
        case 2:
        case 3:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
          next_action = *(unsigned int *)action;
          unlink_action(block, (int *)action);
          record = *(unsigned int *)(action + 12);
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
          action = *(unsigned int *)action;
          break;
        default:
          ccm_template_error(str_unknown_action_2);
          break;
      }
    }
  }
  *(unsigned char *)(block + 36) = 0;
  *(unsigned int *)(block + 40) = 0;
  return bbc_hascode(block);
}
