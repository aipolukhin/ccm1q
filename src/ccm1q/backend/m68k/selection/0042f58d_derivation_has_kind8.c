/* 0042f58d derivation_has_kind8 (READ: the derivation kind has bit 8) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");

int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header)
{
  return (ccm_derivation_kind(type_header) & 8) != 0;
}
