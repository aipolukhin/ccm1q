/* 00485b6f header_is_arithmetic (READ: header_is_integer || header_is_floating) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
int __cdecl header_is_arithmetic(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485b6f");

int __cdecl header_is_arithmetic(SdsTypeHeaderCandidate *type_header)
{
  return ccm_header_is_integer(type_header) || ccm_header_is_floating(type_header);
}
