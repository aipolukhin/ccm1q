/* Inverse of ccm_make_register_load (00421496), from its code: make_node(ASSIGN 51) of a
   REG node of the register (the expression's type) and the expression, the expression's
   type.  So the expression is the right, the register the left REG's, the types alike. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_make_register_load(const InvNode *node, unsigned int *expression, int *register_id)
{
  int opcode, reg;
  unsigned int left, right;
  InvType type, register_type;
  if ( !inv_make_node(node, &opcode, &left, &right, &type) || opcode != 51 || !inv_make_register_node((const InvNode *)left, &reg, &register_type) )
    return 0;
  if ( memcmp(&type, &register_type, 8) || memcmp(&type, &((const InvNode *)right)->type, 8) )
    return 0;
  *expression = right, *register_id = reg;
  return 1;
}
