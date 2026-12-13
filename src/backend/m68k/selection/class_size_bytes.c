#include "compiler_abi.h"
int __cdecl class_size_bytes(unsigned int type_class);

int __cdecl class_size_bytes(unsigned int type_class)
{
  int result;

  switch ( type_class )
  {
    case 2u:
    case 3u:
      result = 1;
      break;
    case 4u:
    case 5u:
    case 0xAu:
    case 0x14u:
      result = 2;
      break;
    case 6u:
    case 7u:
    case 8u:
    case 0xBu:
    case 0x15u:
      result = 4;
      break;
    case 9u:
      result = 8;
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
