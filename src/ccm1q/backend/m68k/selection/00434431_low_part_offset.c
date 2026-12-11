/* 00434431 low_part_offset (READ: the byte offset of a narrower integer's low part in a wider one (DAT_004abc98 layout), -1 when none or not aligned; 00489c3c reads a memory read narrowed at it) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486d8f");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern int register_part_layout[] __asm__("DAT_004abc98");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
int __cdecl low_part_offset(SdsTypeHeaderCandidate *narrow_type, SdsTypeHeaderCandidate *wide_type) __asm__("FUN_00434431");

int __cdecl low_part_offset(SdsTypeHeaderCandidate *narrow_type, SdsTypeHeaderCandidate *wide_type)
{
  int layout; // [esp+Ch] [ebp-28h]
  int narrow_width; // [esp+14h] [ebp-20h]
  int wide_alignment; // [esp+18h] [ebp-1Ch]
  int narrow_kind; // [esp+1Ch] [ebp-18h]
  int wide_width; // [esp+20h] [ebp-14h]
  int part_offset; // [esp+24h] [ebp-10h]
  int wide_kind; // [esp+28h] [ebp-Ch]

  if ( ccm_qualifier_test(wide_type, 0x80u, 2u) )
    return -1;
  wide_kind = type_base_code(wide_type);
  if ( wide_kind == 9 )
    wide_kind = enum_kind_code(wide_type);
  narrow_kind = type_base_code(narrow_type);
  if ( narrow_kind == 9 )
    narrow_kind = enum_kind_code(narrow_type);
  if ( !ccm_header_is_integer(wide_type) || wide_kind == 11 || !ccm_header_is_integer(narrow_type) || narrow_kind == 11 )
    return -1;
  wide_width = ccm_type_widths[wide_kind];
  layout = register_part_layout[wide_width];
  narrow_width = ccm_type_widths[narrow_kind];
  if ( narrow_width > wide_width )
    return -1;
  part_offset = 0;
  while ( narrow_width <= wide_width && (low_bit_masks[4 * narrow_width] & layout) != (register_part_layout[narrow_width] & low_bit_masks[4 * narrow_width]) )
  {
    layout >>= 4;
    --wide_width;
    ++part_offset;
  }
  if ( narrow_width > wide_width )
    return -1;
  wide_alignment = type_alignment(wide_type);
  if ( ((part_offset + wide_alignment) & (type_alignment(narrow_type) - 1)) != 0 )
    return -1;
  else
    return part_offset;
}
