/* 00485d3e type_base_code_is_768 (READ: type_base_code 768) */
#include "ccm1q_raw.h"
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
BOOL __cdecl type_base_code_is_768(_BYTE *type_header) __asm__("FUN_00485d3e");

BOOL __cdecl type_base_code_is_768(_BYTE *type_header)
{
  return type_base_code(type_header) == 768;
}
