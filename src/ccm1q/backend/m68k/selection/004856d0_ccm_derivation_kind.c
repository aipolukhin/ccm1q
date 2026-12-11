/* 004856d0. Read the current derivation kind or decode an inline negative derivation index. */
#include "ccm1q_raw.h"
int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");

int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header)
{
  if ( !type_header->derivation_count )
    return 0;
  if ( type_header->derivation_index >= 0 )
    return type_header->derivation_table[type_header->derivation_index].kind_or_flags;
  return -type_header->derivation_index;
}
