/* Inverse of expressions_equal (00484919), from its code: two trees are equal when both are
   0, or have the same opcode (18 with the same third; mode 0 compatible types, mode 1 the
   same type class; an indirection with the same 0x30 flags, volatile pointers noted in
   DAT_004bb8ac) and: opcodes 4, 14 always; 10, 5 the same value; a CONST the same float or
   the same value and flag 8; 12, 13, 9 the same two words; another leaf class never; else
   the same 0x03 flags for 19, the same third for 48/31, the children equal (mode 1), the
   commutative ones (0x40: 72, 74, 76, 77, 85, 84, 83, 66) also crosswise.  So for the first
   tree and a value the second trees are its equivalence class under those rules (the
   class given by the tree and the mode; inv_expressions_equal_holds reads a tree by them).
   The flag DAT_004bb8ac is set (1) when an indirection pair met in the comparison has a
   volatile pointer (ispvol of either left operand) — then its value before any — else
   left as it was (inv_expressions_equal_marks). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_equal[98] __asm__("DAT_004bd5a0");
extern int __cdecl types_compatible_equal(void *first, void *second) __asm__("FUN_00489a91");
extern int __cdecl same_type_class_equal(void *first, void *second) __asm__("FUN_00484806");
extern int __cdecl header_is_floating_equal(void *header) __asm__("FUN_00485b0e");
extern int __cdecl compare_fp_equal(const void *a, const void *b) __asm__("FUN_0048fbc8");
extern int __cdecl ispvol_equal(const void *header) __asm__("FUN_00485f64");
static int marks;

static int equal(const InvNode *a, const InvNode *b, int mode, int depth)
{
  int op, f, crossed = 0;
  if ( !a || !b )
    return a == b;
  if ( depth > 256 || (op = (signed char)a->opcode_0a) != (signed char)b->opcode_0a )
    return 0;
  if ( op == 18 && a->third_24 != b->third_24 )
    return 0;
  if ( mode == 0 && !types_compatible_equal((void *)b, (void *)a) )
    return 0;
  if ( mode == 1 && !same_type_class_equal((void *)b, (void *)a) )
    return 0;
  if ( op == 19 && ((a->flags_08 ^ b->flags_08) & 0x30) )
    return 0;
  if ( op == 19 && (ispvol_equal((const void *)a->left_1c) || ispvol_equal((const void *)b->left_1c)) )
    marks = 1;
  switch ( op )
  {
    case 4: case 14: return 1;
    case 10: case 5: return b->left_1c == a->left_1c;
    case 8: return header_is_floating_equal((void *)a) ? compare_fp_equal(&a->left_1c, &b->left_1c) == 0 : !((a->flags_08 ^ b->flags_08) & 8) && b->left_1c == a->left_1c;
    case 12: case 13: case 9: return b->left_1c == a->left_1c && b->right_20 == a->right_20;
  }
  f = backend_opcode_class_flags_equal[op];
  if ( f & 0x10 )
    return 0;
  if ( op == 19 && ((a->flags_08 ^ b->flags_08) & 3) )
    return 0;
  if ( (op == 48 || op == 31) && b->third_24 != a->third_24 )
    return 0;
  if ( !equal((const InvNode *)a->left_1c, (const InvNode *)b->left_1c, 1, depth + 1) )
  {
    if ( !(f & 0x40) || (op != 72 && op != 74 && op != 76 && op != 77 && op != 85 && op != 84 && op != 83 && op != 66)
         || !equal((const InvNode *)a->right_20, (const InvNode *)b->left_1c, 1, depth + 1) )
      return 0;
    crossed = 1;
  }
  if ( f & 0x20 )
    return 1;
  if ( !equal(crossed ? (const InvNode *)a->left_1c : (const InvNode *)a->right_20, (const InvNode *)b->right_20, 1, depth + 1) )
    return 0;
  return f & 0x40 ? 1 : equal((const InvNode *)a->third_24, (const InvNode *)b->third_24, 1, depth + 1);
}

int inv_expressions_equal_holds(const InvNode *first, int mode, int value, const InvNode *second)
{
  marks = 0;
  return equal(first, second, mode, 0) == (value != 0);
}

int inv_expressions_equal_marks(const InvNode *first, int mode, const InvNode *second)
{
  marks = 0;
  equal(first, second, mode, 0);
  return marks;
}
