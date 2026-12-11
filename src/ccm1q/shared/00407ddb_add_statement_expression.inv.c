/* Inverse of add_statement_expression (00407ddb), from its code: bb_aen_blk of the current
   block (current_block) and the tree, effects split (1); the value its.  So the trace (its
   record) gives the tree (inv_add_statement_expression_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_statement_expression_member(const void *tree, unsigned int current_before, unsigned int value, const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_BB_AEN_BLK && calls[0].a == current_before && calls[0].b == (unsigned int)tree && calls[0].c == 1
         && calls[0].value == value;
}
