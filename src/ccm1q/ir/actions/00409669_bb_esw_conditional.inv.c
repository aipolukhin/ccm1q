/* Inverse of bb_esw_conditional (00409669), its shape from its code: a conditional's (96/97)
   condition (+0x1c) branched on, then its third operand (+0x24) assigned to the temporary,
   then its second (+0x20), the split effects, the switch on the temporary.  Its records are
   parsed by bb_esw's member with its caller's trace (inv_bb_esw_member, the conditional's
   switch); this gives the operands in the code's order (inv_bb_esw_conditional_operands: 1
   for a conditional, 0 another node). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bb_esw_conditional_operands(const InvNode *conditional, unsigned int *condition, unsigned int *first_assigned, unsigned int *second_assigned)
{
  if ( (signed char)conditional->opcode_0a != 96 && (signed char)conditional->opcode_0a != 97 )
    return 0;
  *condition = conditional->left_1c, *first_assigned = conditional->third_24, *second_assigned = conditional->right_20;
  return 1;
}
