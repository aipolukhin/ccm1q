/* Inverse of constant_is_nonzero (0048b53d), from its code: 0 unless a CONST node without
   flag 8 of a scalar type; an integer's value not 0; a pointer's value folded to its class
   and the long width (fold_pointer_constant) not 0; another scalar's words not +-0 (nonzero).
   So 1 has those nodes: per form the value's care bits (pointer: under the narrower width;
   integer: all; floating: inv_nonzero's zero words excluded); 0 the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl header_is_scalar_nonzero(void *header) __asm__("FUN_00485cd7");
extern int __cdecl header_is_integer_nonzero(void *header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer_nonzero(void *header) __asm__("FUN_00485bb3");
extern int __cdecl backend_type_class_nonzero(void *header) __asm__("FUN_00486135");
extern short long_width_nonzero __asm__("DAT_004bdb8a");

int inv_constant_is_nonzero(InvNode *node, int value)
{
  int in;
  unsigned int low, care, words[2], zero_care[2], zero_bits[2];
  if ( node->opcode_0a != 8 || (node->flags_08 & 8) || !header_is_scalar_nonzero(node) )
    in = 0;
  else if ( header_is_integer_nonzero(node) )
    in = node->left_1c != 0;
  else if ( header_is_pointer_nonzero(node) )
  {
    int c = backend_type_class_nonzero(node), class_bytes = c == 10 || c == 20 ? 2 : 4, size = long_width_nonzero;
    /* the folded word is the value's bits under both widths: not 0 when one of them is set */
    inv_fold_pointer_constant(0, c, size, &low, &care);
    in = (node->left_1c & care) != 0;
    (void)class_bytes;
  }
  else
  {
    words[0] = node->left_1c, words[1] = node->right_20;
    inv_nonzero(zero_care, zero_bits);
    in = !((words[0] & zero_care[0]) == zero_bits[0] && (words[1] & zero_care[1]) == zero_bits[1]);
  }
  return in == (value != 0);
}
