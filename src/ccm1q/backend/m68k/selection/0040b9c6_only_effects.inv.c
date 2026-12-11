/* Inverse of only_effects (0040b9c6), from its code: no input gives 0; the input's pending
   list (+0x10) joined onto *pending (ccm1q_construct_49_50 49, or taken as it is) and
   cleared; the input decayed (decay_operand); a leaf gives 0; an effect node (classes
   0x86, an indirection through a volatile pointer, opcodes 32, 33, 92, 93) itself; a
   unary node its operand's effects; a binary one both operands' (both: make_node 49 of
   them with the right's type; one: it; none: 0); 96/97: effects_of of both arms — some:
   the node made a 97 with them, none: its condition's effects; another opcode
   ccm1q_table_failure (a trap stub).  So a result gives the ways of its root (bits):
   1  an effect node returned (the input it, or an array/function indirection over it);
   2  a comma made of two results (each ways != 0): the input any binary node over their
      inputs (its opcode, type and fields lost);
   4  a 97 conditional with effects_of results as its arms (the input that node: 96 or 97
      before, its arms their inputs, its condition as it is);
   8  (with any of those) under any pure wrappers: unary nodes, binary ones with a pure
      other side, conditionals with pure arms (all lost);
   16 no result: a pure input.
   The pending lists met go onto *pending in the walk's order (inv_ccm_construct_49_50). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_only[98] __asm__("DAT_004bd5a0");
extern int __cdecl ispvol_only(const void *header) __asm__("FUN_00485f64");

int inv_only_effects_effect_node(const InvNode *node)
{
  int op = (signed char)node->opcode_0a;
  return (backend_opcode_class_flags_only[op] & 0x86) || (op == 19 && ispvol_only((const void *)node->left_1c)) || op == 32 || op == 92 || op == 93 || op == 33;
}

int inv_only_effects_node(const InvNode *result, int depth)
{
  int ways = 0, op, opcode;
  unsigned int left, right;
  InvType type;
  if ( !result )
    return 16;
  if ( depth > 4096 )
    return 0;
  op = (signed char)result->opcode_0a;
  if ( inv_only_effects_effect_node(result) )
    ways |= 1;
  if ( op == 49 && inv_make_node(result, &opcode, &left, &right, &type) && left && right && !memcmp(&type, (const InvType *)right, sizeof(type))
       && (inv_only_effects_node((const InvNode *)left, depth + 1) & 7) && (inv_only_effects_node((const InvNode *)right, depth + 1) & 7) )
    ways |= 2;
  if ( op == 97 && !result->unknown_10 && (result->right_20 || result->third_24)
       && (!result->right_20 || inv_effects_of_node((const InvNode *)result->right_20, depth + 1) & 3)
       && (!result->third_24 || inv_effects_of_node((const InvNode *)result->third_24, depth + 1) & 3) )
    ways |= 4;
  return ways ? ways | 8 : 0;
}
