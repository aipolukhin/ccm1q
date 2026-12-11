/* 00486dfd bit_field_kind_code (READ: a bit field's integer code by its byte size (mode word) against the char / short / int widths) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern __int16 short_type_width __asm__("DAT_004bdb86");
extern __int16 int_type_width __asm__("DAT_004bdb88");
unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");

unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header)
{
  int bit_width; // [esp+Ch] [ebp-8h]
  char unsigned_bit; // [esp+10h] [ebp-4h]

  unsigned_bit = type_header->kind_qualifiers & 0x20;
  bit_width = (unsigned __int8)ccm_header_mode_word(type_header);
  if ( char_type_width > bit_width )
    return 2;
  if ( char_type_width == bit_width )
    return unsigned_bit | 2;
  if ( short_type_width > bit_width )
    return 3;
  if ( short_type_width == bit_width )
    return unsigned_bit | 3;
  if ( int_type_width <= bit_width )
    return unsigned_bit | 4;
  return 4;
}
