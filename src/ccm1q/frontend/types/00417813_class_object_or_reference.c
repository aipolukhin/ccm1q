/* 00417813 class_object_or_reference (READ: true for a member pointer (0042f5bd), or a struct (kind 10) that is a pointer to it (one derivation, kind bit 4), a reference to it when allow_reference (bit 8), or the struct itself when not. Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
BOOL __cdecl class_object_or_reference(SdsTypeHeaderCandidate *type_header, int allow_reference) __asm__("FUN_00417813");

BOOL __cdecl class_object_or_reference(SdsTypeHeaderCandidate *type_header, int allow_reference)
{
  return derivation_has_kind16(type_header)
      || (type_header->kind_qualifiers & 0xF) == 0xA
      && (type_header->derivation_count == 1 && (ccm_derivation_kind(type_header) & 4) != 0
       || allow_reference && type_header->derivation_count == 1 && (ccm_derivation_kind(type_header) & 8) != 0
       || !allow_reference && !type_header->derivation_count);
}
