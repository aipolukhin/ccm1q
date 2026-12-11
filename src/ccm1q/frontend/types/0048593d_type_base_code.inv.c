/* Inverse of type_base_code (0048593d), from its code: derivation kind 2 gives 512, 3
   768, another nonzero kind 256; kind 0 gives 10 for base kind 0xC, else the base kind.
   So a code gives its shape: kind 2 or 3 (equal), or kind 0 with the base kinds (10: 10
   and 12); 256 gives every kind but 0, 2, 3 (-1: inv_type_base_code_256 says which). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_type_base_code(int code, InvHeaderShape *shapes)
{
  inv_header_is_pointer_shape_any(&shapes[0]);
  if ( code == 512 || code == 768 )
    return shapes[0].kind_equal = 1, shapes[0].kind_bits = code == 512 ? 2 : 3, 1;
  if ( code == 256 )
    return -1;   /* (every derivation kind but 0, 2, 3: inv_type_base_code_256) */
  if ( code < 0 || code > 15 || code == 12 )
    return 0;
  shapes[0].kind_equal = 1, shapes[0].kind_bits = 0;
  shapes[0].base_kinds = (unsigned int)(1 << code) | (code == 10 ? 1u << 12 : 0);
  return 1;
}

int inv_type_base_code_256(int kind)
{
  return kind != 0 && kind != 2 && kind != 3;
}
