/* Inverse of ccm_make_register_store (004214e2), from its code: make_node(ASSIGN 51) of the
   expression and a REG node of the register, the expression's type.  So the expression is
   the left, the register the right REG's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_make_register_store(const InvNode *node, unsigned int *expression, int *register_id)
{
  int opcode, reg;
  unsigned int left, right;
  InvType type, register_type;
  if ( !inv_make_node(node, &opcode, &left, &right, &type) || opcode != 51 || !inv_make_register_node((const InvNode *)right, &reg, &register_type) )
    return 0;
  if ( memcmp(&type, &register_type, 8) || memcmp(&type, &((const InvNode *)left)->type, 8) )
    return 0;
  *expression = left, *register_id = reg;
  return 1;
}
