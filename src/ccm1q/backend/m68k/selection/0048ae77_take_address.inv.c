/* Inverse of take_address (0048ae77), from its code: a bit field (base code 11) gives a
   message and make_int_constant(0); an indirection (opcode 19) gives its operand — a
   variable's symbol (or, under an ADD with a constant, that variable's) marked
   address-taken (flag 0x400; a register one gives a message and the constant 0); a node of
   class 2 or 96/97 with base code 10 make_address_node; else a message and the constant 0
   (the opt_50 dialect's 0042e94b is a trap stub of the build).  So a result gives the
   ways: bit 0 a constant 0 (the operand any of those), bit 1 an address node (the operand
   its left: of class 2 or 96/97, base code 10, not an indirection, the node's type the
   pointer to its type), bit 2 the operand of
   an indirection (the indirection's other fields any; the result a variable, or an ADD of
   a variable and a constant, has that variable's symbol marked 0x400 (before any) and not
   a register one (0x800); another result as it is).  -1 under the opt_50 dialect (its
   0042e94b a trap stub). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_50_dialect_address __asm__("DAT_004be690");
extern char backend_opcode_class_flags_address[98] __asm__("DAT_004bd5a0");
extern int __cdecl type_base_code_address(const void *operand) __asm__("FUN_0048593d");

static int symbol_marked(const InvNode *variable)
{
  unsigned int flags = *(const unsigned int *)((const char *)variable->left_1c + 8);
  return (flags & 0x400) && !(flags & 0x800);
}

int inv_take_address(InvNode *result, unsigned int *operand)
{
  int ways = 0, value, op = (signed char)result->opcode_0a;
  unsigned int header;
  InvPointerTypeSource source;
  if ( opt_50_dialect_address )
    return -1;
  if ( inv_make_int_constant(result, &value) && value == 0 )
    ways |= 1;
  if ( inv_make_address_node(result, &header, &source) )
  {
    const InvNode *left = (const InvNode *)header;
    int left_op = (signed char)left->opcode_0a;
    if ( left_op != 19 && ((backend_opcode_class_flags_address[left_op] & 2) || left_op == 96 || left_op == 97) && type_base_code_address(left) == 10
         && inv_make_pointer_type_source_holds(&source, &left->type) )
      ways |= 2, *operand = header;
  }
  if ( op == 9 )
    ways |= symbol_marked(result) ? 4 : 0;
  else if ( op == 72 )
  {
    const InvNode *left = (const InvNode *)result->left_1c, *right = (const InvNode *)result->right_20, *variable = 0;
    if ( left->opcode_0a == 9 && right->opcode_0a == 8 )
      variable = left;
    else if ( right->opcode_0a == 9 && left->opcode_0a == 8 )
      variable = right;
    ways |= !variable || symbol_marked(variable) ? 4 : 0;
  }
  else
    ways |= 4;
  return ways;
}
