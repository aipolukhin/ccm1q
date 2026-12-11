/* Inverse of is_foldable_leaf (0043db40), from its code: a leaf (class 0x10) that is a
   CONST (8) without flag 8 of a pointer or integer type (header_is_pointer,
   ccm_header_is_integer), or a VARIABLE (9), 12 or 13.  So the value is read by the same
   rule (inv_is_foldable_leaf_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_foldable[98] __asm__("DAT_004bd5a0");
extern int __cdecl header_is_pointer_foldable(const void *header) __asm__("FUN_00485bb3");
extern int __cdecl header_is_integer_foldable(const void *header) __asm__("FUN_00485a6d");

int inv_is_foldable_leaf_holds(const InvNode *node, int value)
{
  int op = node ? (signed char)node->opcode_0a : 0, in = 0;
  if ( node && (backend_opcode_class_flags_foldable[op] & 0x10) )
    in = op == 8 ? !(node->flags_08 & 8) && (header_is_pointer_foldable(node) || header_is_integer_foldable(node)) : op == 9 || op == 12 || op == 13;
  return in == (value != 0);
}
