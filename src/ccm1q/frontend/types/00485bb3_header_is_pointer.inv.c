/* Inverse of header_is_pointer (00485bb3), from its code: the derivation kind's bit 4.
   So 1 has the headers of that shape, 0 the rest (complement).

   Header shapes (the type predicates' preimages): the derivations (none, some, any), the
   derivation kind under a care mask (or equal), the base kinds (bits of kind & 15), the
   qualifier bits, the depth-1 kind 0, the function descriptor's flag 2;
   inv_header_is_pointer_shape_holds reads those features with the compiler's own readers. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl derivation_kind_shape(InvType *header) __asm__("FUN_004856d0");
extern int __cdecl derivation_kind_at_shape(InvType *header, int depth) __asm__("FUN_0048572d");
extern unsigned int __cdecl function_descriptor_shape(InvType *header) __asm__("FUN_004857aa");
extern void __cdecl header_base_step_shape(InvType *source, InvType *destination) __asm__("FUN_00486a80");

void inv_header_is_pointer_shape_any(InvHeaderShape *s)
{
  s->derived = -1, s->kind_care = 0, s->kind_bits = 0, s->kind_equal = 0, s->base_kinds = 0xffff;
  s->qualifier_care = 0, s->qualifier_bits = 0, s->kind1_zero = 0, s->descriptor_flag2 = -1;
  s->self_pointer = 0, s->steps = 0, s->strip_arrays = 0, s->kind_not = -1;
}

int inv_header_is_pointer_shape_holds(const InvHeaderShape *s, InvType *header)
{
  InvType stepped;
  int kind, k;
  if ( s->self_pointer && !(derivation_kind_shape(header) & 4) )
    return 0;
  if ( s->steps || s->strip_arrays )
  {
    stepped = *header;
    for ( k = 0; k < s->steps; ++k )
      header_base_step_shape(&stepped, &stepped);
    while ( s->strip_arrays && derivation_kind_shape(&stepped) == 3 )
      header_base_step_shape(&stepped, &stepped);
    header = &stepped;
  }
  if ( s->derived >= 0 && (header->derivation_count != 0) != s->derived )
    return 0;
  if ( !(s->base_kinds >> (header->kind_qualifiers & 15) & 1) || (header->kind_qualifiers & s->qualifier_care) != s->qualifier_bits )
    return 0;
  kind = derivation_kind_shape(header);
  if ( s->kind_equal ? kind != s->kind_bits : (kind & s->kind_care) != s->kind_bits )
    return 0;
  if ( kind == s->kind_not )
    return 0;
  if ( s->kind1_zero && derivation_kind_at_shape(header, 1) )
    return 0;
  if ( s->descriptor_flag2 >= 0 && ((*(unsigned char *)(function_descriptor_shape(header) + 4) & 2) != 0) != s->descriptor_flag2 )
    return 0;
  return 1;
}

int inv_header_is_pointer_shapes_hold(const InvHeaderShape *s, int n, int complement, InvType *header)
{
  int k, in = 0;
  for ( k = 0; k < n && !in; ++k )
    in = inv_header_is_pointer_shape_holds(&s[k], header);
  return in != complement;
}

int inv_header_is_pointer(int value, InvHeaderShape *shapes, int *complement)
{
  inv_header_is_pointer_shape_any(&shapes[0]);
  shapes[0].kind_care = 4, shapes[0].kind_bits = 4;
  *complement = !value;
  return 1;
}
