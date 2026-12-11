/* Inverse of append_expression (00407dff), from its code: bb_aen_blk of the block and the
   tree, effects split (1); the value its.  So the trace (its record) gives the block and the
   tree (inv_append_expression_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_append_expression_member(unsigned int block, const void *tree, unsigned int value, const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_BB_AEN_BLK && calls[0].a == block && calls[0].b == (unsigned int)tree && calls[0].c == 1
         && calls[0].value == value;
}
