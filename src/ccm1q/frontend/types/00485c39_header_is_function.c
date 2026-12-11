/* 00485c39 header_is_function (READ: derivation kind 2) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");

int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header)
{
  return ccm_derivation_kind(type_header) == 2;
}
