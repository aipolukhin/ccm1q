#include "compiler_abi.h"
int __cdecl ccm_is_address_register_id(int register_id);

int __cdecl ccm_is_address_register_id(int register_id)
{
  int result;

  switch ( register_id )
  {
    case -1:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
      result = 1;
      break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
      result = 0;
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
