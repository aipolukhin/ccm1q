/* Inverse of low_part_offset (00434431), from its code: -1 for a volatile target
   (ccm_qualifier_test 0x80/2), a non-integer or a bit field on either side (enums by their
   kind codes), a wider source; else the offset of the source's width's nibbles in the
   target's register layout (register_part_layout, compared under low_bit_masks), -1 when
   none or when that offset plus the target's alignment is not a multiple of the source's.
   The types are not changed: the pairs giving a value are read by those rules
   (inv_low_part_offset_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short type_widths_low[16] __asm__("DAT_004bdb80");
extern int register_part_layout_low[16] __asm__("DAT_004abc98");
extern int low_bit_masks_low[34] __asm__("DAT_004b5550");
extern int __cdecl qualifier_test_low(const void *header, unsigned int qualifier_mask, unsigned int kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl type_base_code_low(const void *header) __asm__("FUN_0048593d");
extern int __cdecl enum_kind_code_low(const void *header) __asm__("FUN_00486d8f");
extern int __cdecl header_is_integer_low(const void *header) __asm__("FUN_00485a6d");

int inv_low_part_offset_holds(const InvType *source, const InvType *target, int value)
{
  int t, s, wt, layout, ws, offset = 0, at, as;
  if ( qualifier_test_low(target, 0x80, 2) )
    return value == -1;
  if ( (t = type_base_code_low(target)) == 9 )
    t = enum_kind_code_low(target);
  if ( (s = type_base_code_low(source)) == 9 )
    s = enum_kind_code_low(source);
  if ( !header_is_integer_low(target) || t == 11 || !header_is_integer_low(source) || s == 11 )
    return value == -1;
  wt = type_widths_low[t], layout = register_part_layout_low[wt], ws = type_widths_low[s];
  if ( ws > wt )
    return value == -1;
  while ( ws <= wt && (low_bit_masks_low[4 * ws] & layout) != (register_part_layout_low[ws] & low_bit_masks_low[4 * ws]) )
    layout >>= 4, --wt, ++offset;
  if ( ws > wt )
    return value == -1;
  if ( (at = inv_type_alignment_value(target, 0)) < 0 || (as = inv_type_alignment_value(source, 0)) < 0 )
    return -1;
  return value == (((offset + at) & (as - 1)) ? -1 : offset);
}
