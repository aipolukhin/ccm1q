/* 00485bb3 header_is_pointer (READ: derivation kind & 4 (a pointer); was ccm_header_is_second_integer) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");

int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header)
{
  return (ccm_derivation_kind(type_header) & 4) != 0;
}
