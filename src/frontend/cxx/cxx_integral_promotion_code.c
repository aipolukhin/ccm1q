/* Returns the scalar promotion code, including the signedness and width of bit-fields. */
#include "compiler_abi.h"
extern int __cdecl type_base_code(SdsTypeHeader *);
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *);
extern short ccm_type_widths[];
extern short int_type_width;
int __cdecl cxx_integral_promotion_code(SdsTypeHeader *source_type);

int __cdecl cxx_integral_promotion_code(SdsTypeHeader *source_type)
{
  const int base_code = type_base_code(source_type);
  switch ( base_code )
  {
    case 6:
      return 7;
    case 4:
    case 5:
    case 7:
      return 0;
    case 9:
      return 4;
    case 11:
    {
      const unsigned char bit_field_kind = bit_field_kind_code(source_type);
      if ( (bit_field_kind & 0x20) != 0 && ccm_type_widths[bit_field_kind & 0xf] >= int_type_width )
        return 36;
      return 4;
    }
    default:
      if ( (source_type->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 && ccm_type_widths[base_code] >= int_type_width )
        return 36;
      return 4;
  }
}
