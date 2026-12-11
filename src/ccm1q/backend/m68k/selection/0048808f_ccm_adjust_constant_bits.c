/* 0048808f. Sign-extend a byte or halfword bit pattern according to the type. */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_class(_BYTE *constant_word) __asm__("FUN_00486135");
extern _DWORD __cdecl class_size_bytes(int) __asm__("FUN_004863f0");
unsigned int __cdecl ccm_adjust_constant_bits(int constant_word, _BYTE *type_header) __asm__("FUN_0048808f");

unsigned int __cdecl ccm_adjust_constant_bits(int constant_word, _BYTE *type_header)
{
  int type_class; // eax
  int width_bytes; // [esp+Ch] [ebp-4h]

  type_class = backend_type_class(type_header);
  width_bytes = class_size_bytes(type_class);
  if ( width_bytes == 1 )
  {
    if ( (constant_word & 0x80u) != 0 )
      return constant_word | 0xFFFFFF00;
  }
  else if ( width_bytes == 2 && (constant_word & 0x8000) != 0 )
  {
    return constant_word | 0xFFFF0000;
  }
  return constant_word;
}
