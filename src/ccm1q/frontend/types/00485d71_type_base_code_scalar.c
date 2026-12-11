/* 00485d71 type_base_code_scalar (READ: type_base_code 10, 768 or 512) */
#include "ccm1q_raw.h"
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
BOOL __cdecl type_base_code_scalar(_BYTE *type_header) __asm__("FUN_00485d71");

BOOL __cdecl type_base_code_scalar(_BYTE *type_header)
{
  int base_kind; // [esp+Ch] [ebp-4h]

  base_kind = type_base_code(type_header);
  return base_kind == 10 || base_kind == 768 || base_kind == 512;
}
