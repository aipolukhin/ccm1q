/* 00462c01 alias_access_kind (READ: an access kind of a symbol's bits and the type class) */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
char __cdecl alias_access_kind(int object_address, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00462c01");

char __cdecl alias_access_kind(int object_address, SdsTypeHeaderCandidate *type_header)
{
  int type_class; // [esp+Ch] [ebp-10h]
  bool has_first_access_flag; // [esp+14h] [ebp-8h]
  char access_class; // [esp+18h] [ebp-4h]

  if ( (*(_BYTE *)(object_address + 9) & 3) != 0 )
  {
    has_first_access_flag = (*(_BYTE *)(object_address + 9) & 1) != 0;
    switch ( backend_type_class(type_header) )
    {
      case 2:
      case 3:
        access_class = 0;
        break;
      case 4:
      case 5:
        access_class = 1;
        break;
      case 6:
      case 7:
        access_class = 2;
        break;
      case 8:
        access_class = 3;
        break;
      case 9:
        access_class = 4;
        break;
      case 10:
      case 20:
        access_class = 5;
        break;
      case 11:
      case 21:
        access_class = 6;
        break;
      default:
        access_class = 1;
        break;
    }
    return access_class & 7 | (8 * has_first_access_flag);
  }
  else
  {
    type_class = backend_type_class(type_header);
    if ( type_class >= 20 && type_class <= 21 )
      return 17;
    else
      return 16;
  }
}
