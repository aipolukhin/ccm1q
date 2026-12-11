/* 0046fea0. Map a type header and its derivation to the selector used by backend rules. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl backend_type_size_bytes(int) __asm__("FUN_004866cd");
extern _DWORD __cdecl type_alignment(int) __asm__("FUN_00486713");
int __cdecl backend_query_type_selector(int selector_type) __asm__("FUN_0046fea0");

int __cdecl backend_query_type_selector(int selector_type)
{
  int selector_size; // [esp+Ch] [ebp-8h]

  selector_size = backend_type_size_bytes(selector_type);
  if ( type_alignment(selector_type) == 1 || (selector_size & 1) != 0 )
  {
    switch ( selector_size )
    {
      case 1:
        return 1;
      case 2:
        return 2;
      case 3:
        return 3;
      case 4:
        return 4;
      default:
        if ( selector_size > 0x10000 )
          return 49;
        else
          return 48;
    }
  }
  else
  {
    switch ( selector_size )
    {
      case 2:
        return 18;
      case 4:
        return 20;
      case 6:
        return 22;
      case 8:
        return 24;
      case 10:
        return 26;
      case 12:
        return 28;
      case 16:
        return 32;
      default:
        if ( (selector_size & 3) != 0 )
        {
          if ( selector_size > 262146 )
            return 53;
          else
            return 52;
        }
        else if ( selector_size > 0x40000 )
        {
          return 51;
        }
        else
        {
          return 50;
        }
    }
  }
}
