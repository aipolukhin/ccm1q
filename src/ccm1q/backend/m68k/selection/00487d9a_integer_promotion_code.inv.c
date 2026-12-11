/* Inverse of integer_promotion_code (00487d9a), from its code: raw base code 9 gives 4;
   11 the bit field's code: 36 when unsigned and its width at least int's, else 4; 2, 3 the
   same with the header's unsigned bit and that class's width; another code the code with
   the unsigned bit.  So for a raw code and a promoted code: the header's unsigned bit
   (-1 any; or for 11 the field codes giving it): 1 when possible, 0 else. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short type_widths_promotion[16] __asm__("DAT_004bdb80");
extern short int_width_promotion __asm__("DAT_004bdb88");

int inv_integer_promotion_code(int raw_base_code, int code, int *unsigned_bit, unsigned int *field_codes)
{
  int k;
  *unsigned_bit = -1, *field_codes = 0;
  switch ( raw_base_code )
  {
    case 9:
      return code == 4;
    case 11:
      /* the field codes whose promotion is the code: bit k for code k, bit k + 8 for k | 0x20 */
      for ( k = 2; k <= 4; ++k )
      {
        int wide = type_widths_promotion[k] >= int_width_promotion;
        if ( code == (wide ? 36 : 4) )
          *field_codes |= 1u << (k + 8);
        if ( code == 4 )
          *field_codes |= 1u << k;
      }
      return *field_codes != 0;
    case 2:
    case 3:
      if ( code == 36 )
        return type_widths_promotion[raw_base_code] >= int_width_promotion ? (*unsigned_bit = 0x20, 1) : 0;
      if ( code == 4 )
        return type_widths_promotion[raw_base_code] >= int_width_promotion ? (*unsigned_bit = 0, 1) : 1;
      return 0;
    default:
      if ( (code & ~0x20) != raw_base_code && !(raw_base_code & 0x20 && code == raw_base_code) )
        return 0;
      *unsigned_bit = raw_base_code & 0x20 ? -1 : code & 0x20;
      return 1;
  }
}
