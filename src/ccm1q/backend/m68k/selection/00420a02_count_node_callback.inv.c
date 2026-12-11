/* Inverse of count_node_callback (00420a02), from its code: tree_node_count one more (its
   node unused).  So the count before is one less. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int tree_node_count_inverse __asm__("DAT_004b74e0");

int inv_count_node_callback(void)
{
  return tree_node_count_inverse - 1;
}
