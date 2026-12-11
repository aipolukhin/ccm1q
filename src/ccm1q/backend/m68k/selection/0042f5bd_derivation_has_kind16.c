/* 0042f5bd derivation_has_kind16 (READ: the derivation kind has bit 0x10) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");

int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header)
{
  return (ccm_derivation_kind(type_header) & 0x10) != 0;
}
