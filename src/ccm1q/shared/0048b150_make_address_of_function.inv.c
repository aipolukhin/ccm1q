/* Inverse of make_address_of_function (0048b150), from its code: take_address of the node,
   its value.  So the preimages are take_address's (inv_make_address_of_function_node: its
   inverse's ways and operand). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_address_of_function_node(InvNode *result, unsigned int *operand)
{
  return inv_take_address(result, operand);
}
