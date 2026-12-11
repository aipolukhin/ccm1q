/* Inverse of count_type_class_use (0046267a), from its code: count_alias_use_25 of the
   node's type class (backend_type_class), and, for a node flagged 4 (+8), of its preserved
   class (+0x2c) too; the value the second's count, else the node.  Both counts go to the
   current handle's first class use (add_alias_class_use: the first with a class).  So the
   node gives the use (its +0x14) and the counter before: the after's less one, or two for
   a flagged node.  1 when the value is so (*counter_before). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_count_type_class_use(const unsigned int *node, int value, int *counter_before)
{
  const unsigned char *use = (const unsigned char *)node[5];
  int twice = (((const unsigned char *)node)[8] & 4) != 0;
  if ( !use )
    return 0;
  *counter_before = (signed char)(use[0x25] - (twice ? 2 : 1));
  return twice ? (signed char)use[0x25] == (signed char)value : value == (int)node;
}
