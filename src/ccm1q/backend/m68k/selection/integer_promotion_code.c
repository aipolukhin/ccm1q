#include "compiler_abi.h"
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
extern short int_type_width;
int __cdecl integer_promotion_code(SdsTypeHeader *type_header, int raw_base_code);

int __cdecl integer_promotion_code(SdsTypeHeader *type_header, int raw_base_code)
{
  unsigned char bit_field_kind;

  switch ( raw_base_code )
  {
    case 9:
      return 4;
    case 11:
      bit_field_kind = bit_field_kind_code(type_header);
      if ( (bit_field_kind & 0x20) != 0 && ccm_type_widths[bit_field_kind & 0xF] >= int_type_width )
        return 36;
      else
        return 4;
    case 2:
    case 3:
      if ( (type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 && ccm_type_widths[raw_base_code] >= int_type_width )
        return 36;
      else
        return 4;
    default:
      return raw_base_code | type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED;
  }
}
