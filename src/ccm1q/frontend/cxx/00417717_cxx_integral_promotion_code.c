/* 00417717 cxx_integral_promotion_code (READ: IDA. Returns the scalar promotion code, including the signedness and width of bit-fields.) */
#include "ccm1q_raw.h"
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *) __asm__("FUN_0048593d");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *) __asm__("FUN_00486dfd");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern __int16 int_type_width __asm__("DAT_004bdb88");
int __cdecl cxx_integral_promotion_code(SdsTypeHeaderCandidate *source_type) __asm__("FUN_00417717");

int __cdecl cxx_integral_promotion_code(SdsTypeHeaderCandidate *source_type)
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
      if ( (source_type->kind_qualifiers & 0x20) != 0 && ccm_type_widths[base_code] >= int_type_width )
        return 36;
      return 4;
  }
}
