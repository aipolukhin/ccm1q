/* Inverse of backend_copy_expression_node (00455323), from its code: a node allocated and the 48 bytes copied, +0x18 cleared.  So the source
   is the copy with +0x18 any. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_backend_copy_expression_node(const InvNode *copy, InvNode *source)
{
  if ( copy->unknown_18 )
    return 0;
  *source = *copy;
  return 1;
}
