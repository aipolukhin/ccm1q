/* 004857d4. Read the packed mode word from the current derivation entry. */
#include "ccm1q_raw.h"
unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");

unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header)
{
  return type_header->derivation_table[type_header->derivation_index].polymorphic_payload;
}
