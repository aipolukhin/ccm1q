/* 00486a80. Copy a type header while advancing one step toward the base type. */
#include "ccm1q_raw.h"
void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");

void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination)
{
  destination->kind_qualifiers = source->kind_qualifiers;
  destination->derivation_count = source->derivation_count - 1;
  destination->derivation_table = source->derivation_table;
  if ( source->derivation_index >= 0 )
    destination->derivation_index = source->derivation_index + 1;
  else
    destination->derivation_index = 0;
}
