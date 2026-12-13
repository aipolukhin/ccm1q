#include "compiler_abi.h"
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int __cdecl type_base_code(unsigned char *);
extern int __cdecl enum_kind_code(SdsTypeHeader *type_header);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
extern int register_part_layout[];
extern int low_bit_masks[34];
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
int __cdecl low_part_offset(SdsTypeHeader *narrow_type, SdsTypeHeader *wide_type);

int __cdecl low_part_offset(SdsTypeHeader *narrow_type, SdsTypeHeader *wide_type)
{
  int layout;
  int narrow_width;
  int wide_alignment;
  int narrow_kind;
  int wide_width;
  int part_offset;
  int wide_kind;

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
