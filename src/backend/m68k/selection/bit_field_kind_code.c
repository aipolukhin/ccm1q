#include "compiler_abi.h"
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern short char_type_width;
extern short short_type_width;
extern short int_type_width;
unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);

unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header)
{
  int bit_width;
  char unsigned_bit;

  unsigned_bit = type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED;
  bit_width = (unsigned char)ccm_header_mode_word(type_header);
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
