/* 0042f647 is_struct_or_union_type (READ: true when the type header has no derivation and its kind (low nibble) is 10 (struct) or 12 (union). Restored in Phase 8 (the C path of an invalid struct conversion, measured: tools/audit/coverage/u20; Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");

int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type)
{
  int result; // eax
  int base_kind; // [esp+Ch] [ebp-4h]

  result = false;
  if ( !source_type->derivation_count )
  {
    base_kind = source_type->kind_qualifiers & 0xF;
    if ( base_kind == 10 || base_kind == 12 )
      return true;
  }
  return result;
}
