/* 0048572d derivation_kind_at (READ: the derivation kind at a depth (0 the outermost; the inline form's first, then the table)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int depth) __asm__("FUN_0048572d");

int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int depth)
{
  SdsDerivationEntryCandidate *derivation_table; // [esp+Ch] [ebp-4h]

  if ( type_header->derivation_count <= depth )
    return 0;
  if ( !depth )
    return ccm_derivation_kind(type_header);
  derivation_table = type_header->derivation_table;
  if ( type_header->derivation_index >= 0 )
    return derivation_table[depth + type_header->derivation_index].kind_or_flags;
  else
    return derivation_table[depth - 1].kind_or_flags;
}
