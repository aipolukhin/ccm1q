/* 00487afe derivation_entry_count (READ: the derivations in a type table (an inline first one excluded) plus one for struct/union kinds 9..12) */
#include "ccm1q_raw.h"
int __cdecl derivation_entry_count(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487afe");

int __cdecl derivation_entry_count(SdsTypeHeaderCandidate *type_header)
{
  BOOL is_aggregate; // [esp+Ch] [ebp-8h]
  int derivation_count; // [esp+10h] [ebp-4h]

  derivation_count = type_header->derivation_count;
  if ( type_header->derivation_count && type_header->derivation_index < 0 )
    --derivation_count;
  is_aggregate = (type_header->kind_qualifiers & 0xFu) >= 9 && (type_header->kind_qualifiers & 0xFu) <= 0xC;
  return is_aggregate + derivation_count;
}
