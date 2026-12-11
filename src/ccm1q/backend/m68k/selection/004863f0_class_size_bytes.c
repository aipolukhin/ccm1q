/* 004863f0 class_size_bytes (READ: a backend type class's size in bytes (2/3: 1, 4/5/0xa/0x14: 2, 6/7/8/0xb/0x15: 4, 9: 8)) */
#include "ccm1q_raw.h"
int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");

int __cdecl class_size_bytes(unsigned int type_class)
{
  int result; // eax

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
