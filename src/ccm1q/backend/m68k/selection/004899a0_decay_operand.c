/* 004899a0 decay_operand (READ: base codes 768/512 (array, function) become their address (0048ae77); a pointer step for arrays) */
#include "ccm1q_raw.h"
extern void __cdecl cxx_normalize_member_or_constant_operand(SdsNodeCandidate **) __asm__("FUN_0042e626");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl type_base_code(_BYTE *a1) __asm__("FUN_0048593d");
extern _DWORD __cdecl take_address(_BYTE *) __asm__("FUN_0048ae77");
extern int __cdecl ccm_header_base_step(int a1, int a2) __asm__("FUN_00486a80");
extern _DWORD __cdecl make_pointer_type(_BYTE *, _BYTE *) __asm__("FUN_00486adc");
_BYTE *__cdecl decay_operand(_BYTE *operand) __asm__("FUN_004899a0");

_BYTE *__cdecl decay_operand(_BYTE *operand)
{
  int base_code; // [esp+Ch] [ebp-10h]
  _BYTE element_type[8]; // [esp+10h] [ebp-Ch] BYREF
  _BYTE *original_operand; // [esp+18h] [ebp-4h]

  if ( opt_50_dialect )
    cxx_normalize_member_or_constant_operand((SdsNodeCandidate **)&operand);
  original_operand = operand;
  base_code = type_base_code(operand);
  if ( base_code == 768 || base_code == 512 )
  {
    operand = (_BYTE *)take_address(operand);
    if ( base_code == 768 )
    {
      ccm_header_base_step((int)operand, (int)element_type);
      ccm_header_base_step((int)element_type, (int)element_type);
      make_pointer_type(element_type, operand);
    }
  }
  return operand;
}
