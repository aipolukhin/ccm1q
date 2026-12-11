/* 004857aa. Read the function descriptor payload from the current derivation entry. */
#include "ccm1q_raw.h"
unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");

unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header)
{
  return type_header->derivation_table[type_header->derivation_index].polymorphic_payload;
}
