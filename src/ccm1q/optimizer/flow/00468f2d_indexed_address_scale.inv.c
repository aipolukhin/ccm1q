/* Inverse of indexed_address_scale (00468f2d), from its code: an ADD of addresses (52, not a
   bit field): of a pointer to a scalar non-float type, a CONST right (no flag 8) of a small
   scale (is_small_scale) and an indirection left of a leaf, the pointed type's size the
   scale's magnitude; or of an integer type, a CONST right of 1 or -1 and such a left: *sign
   the scale's being not negative, *scale it, the value the leaf's +0x0c; else 0 (*sign and
   *scale kept).  So the value and the outs are read by the same tests
   (inv_indexed_address_scale_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_scale[98] __asm__("DAT_004bd5a0");
extern int __cdecl bit_field_scale(const void *header) __asm__("FUN_00485acf");
extern int __cdecl is_pointer_scale(const void *header) __asm__("FUN_00485bb3");
extern void __cdecl base_step_scale(const void *source, void *destination) __asm__("FUN_00486a80");
extern int __cdecl is_scalar_scale(const void *header) __asm__("FUN_00485cd7");
extern int __cdecl is_floating_scale(const void *header) __asm__("FUN_00485b0e");
extern int __cdecl is_integer_scale(const void *header) __asm__("FUN_00485a6d");
extern int __cdecl backend_type_class_scale(const void *header) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes_scale(int type_class) __asm__("FUN_004863f0");

/* the leaf of an indirection left (0 when not so) */
static const InvNode *indirect_leaf(const InvNode *node)
{
  const InvNode *left = (const InvNode *)node->left_1c, *leaf;
  if ( left->opcode_0a != 19 )
    return 0;
  leaf = (const InvNode *)left->left_1c;
  return backend_opcode_class_flags_scale[(signed char)leaf->opcode_0a] & 0x10 ? leaf : 0;
}

int inv_indexed_address_scale_holds(const InvNode *node, unsigned int value, int sign, int scale, int sign_before, int scale_before)
{
  InvType source, destination;
  const InvNode *right, *leaf;
  int k;
  if ( !node || node->opcode_0a != 52 || bit_field_scale(node) )
    return value == 0 && sign == sign_before && scale == scale_before;
  memcpy(&source, node, sizeof(source));
  right = (const InvNode *)node->right_20;
  if ( is_pointer_scale(&source) )
  {
    base_step_scale(&source, &destination);
    if ( is_scalar_scale(&destination) && !is_floating_scale(&destination) && right->opcode_0a == 8 && !(right->flags_08 & 8) )
    {
      k = (int)right->left_1c;
      if ( (k == -4 || k == -2 || k == -1 || k == 1 || k == 2 || k == 4) && (leaf = indirect_leaf(node)) )
      {
        /* (the code steps the source itself here: a size miss tests the pointed type next) */
        InvType pointed;
        base_step_scale(&source, &pointed);
        source = pointed;
        if ( class_size_bytes_scale(backend_type_class_scale(&source)) == (k < 0 ? -k : k) )
          return value == *(const unsigned int *)((const unsigned char *)leaf + 12) && sign == (k >= 0) && scale == k;
      }
    }
  }
  if ( is_integer_scale(&source) && right->opcode_0a == 8 && !(right->flags_08 & 8) )
  {
    k = (int)right->left_1c;
    if ( (k == 1 || k == -1) && (leaf = indirect_leaf(node)) )
      return value == *(const unsigned int *)((const unsigned char *)leaf + 12) && sign == (k >= 0) && scale == k;
  }
  return value == 0 && sign == sign_before && scale == scale_before;
}
