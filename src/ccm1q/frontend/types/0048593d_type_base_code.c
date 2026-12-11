/* 0048593d type_base_code (READ: returns 256/512/768 for a derivation (pointer, function, array), 10 for kind 0xC, else the kind code) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(int a1) __asm__("FUN_004856d0");
int __cdecl type_base_code(_BYTE *header_bytes) __asm__("FUN_0048593d");

int __cdecl type_base_code(_BYTE *header_bytes)
{
  int kind; // [esp+Ch] [ebp-8h]

  kind = ccm_derivation_kind((int)header_bytes);
  if ( kind )
  {
    if ( kind == 2 )
    {
      return 512;
    }
    else if ( kind == 3 )
    {
      return 768;
    }
    else
    {
      return 256;
    }
  }
  else if ( (*header_bytes & 0xF) == 0xC )
  {
    return 10;
  }
  else
  {
    return *header_bytes & 0xF;
  }
}
