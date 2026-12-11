/* Inverse of normalize_constant (004545d9), from its code: a CONST node without flag 8 of
   an integer kind (integer_kind_code) has its value folded to the kind's width, signed
   unless 0x20 (fold_to_width); of a 4-byte floating kind its double narrowed to a float
   and back (narrow_float_encoding, convert_scalar_to_pair); other nodes stay.  So: the
   value's low bits (*care/*bits) for an integer; for a float the doubles narrowing to one of
   the floats the value's double comes back from (pieces); else the node as it is. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl integer_kind_code_normalize(void *header) __asm__("FUN_00486ebb");
extern int __cdecl header_is_floating_normalize(void *header) __asm__("FUN_00485b0e");
extern short type_widths_normalize[16] __asm__("DAT_004bdb80");
extern int low_bit_masks_normalize[34] __asm__("DAT_004b5550");

int inv_normalize_constant(InvNode *node, InvNormalizedConstant *before)
{
  int code;
  memset(before, 0, sizeof(*before));
  if ( node->opcode_0a != 8 || (node->flags_08 & 8) )
    return before->form = 0, 1;
  if ( (code = integer_kind_code_normalize(node)) )
  {
    before->form = 1;
    if ( !inv_fold_to_width(node->left_1c, 8 * type_widths_normalize[code & 15], !(code & 0x20), &before->bits) )
      return 0;
    before->care = (unsigned int)low_bit_masks_normalize[8 * type_widths_normalize[code & 15]];
    return 1;
  }
  if ( header_is_floating_normalize(node) && type_widths_normalize[node->type.kind_qualifiers & 15] == 4 )
  {
    unsigned int floats[2], words[2];
    int f, n;
    words[0] = node->left_1c, words[1] = node->right_20;
    before->form = 2, before->pieces = 0;
    for ( n = inv_ccm1q_convert_scalar_to_pair(words, floats), f = 0; f < n; ++f )
      before->pieces += inv_ccm_narrow_float_encoding(floats[f], before->piece + before->pieces, 256 - before->pieces);
    return before->pieces > 0;
  }
  return before->form = 0, 1;
}

int inv_normalize_constant_holds(const InvNormalizedConstant *before, const unsigned int *words)
{
  if ( before->form == 1 )
    return (words[0] & before->care) == before->bits;
  if ( before->form == 2 )
    return inv_ccm_narrow_float_encoding_pieces_hold(before->piece, before->pieces, words);
  return 1;
}
