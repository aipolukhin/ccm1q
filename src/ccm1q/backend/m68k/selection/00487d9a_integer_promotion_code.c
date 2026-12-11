/* 00487d9a integer_promotion_code (READ: char/short (and bit fields 11) to int, or unsigned int when as wide as int; else the code with the unsigned bit) */
#include "ccm1q_raw.h"
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern __int16 int_type_width __asm__("DAT_004bdb88");
int __cdecl integer_promotion_code(SdsTypeHeaderCandidate *type_header, int raw_base_code) __asm__("FUN_00487d9a");

int __cdecl integer_promotion_code(SdsTypeHeaderCandidate *type_header, int raw_base_code)
{
  unsigned __int8 bit_field_kind; // al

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
      if ( (type_header->kind_qualifiers & 0x20) != 0 && ccm_type_widths[raw_base_code] >= int_type_width )
        return 36;
      else
        return 4;
    default:
      return raw_base_code | type_header->kind_qualifiers & 0x20;
  }
}
