/* Inverse of count_same_expression (00420b7d), a walker callback, from its code: a node
   the same expression (ccm_same_expression) as same_expression_target is counted
   (same_expression_count), the first one kept (first_same_expression, when the count
   was 0); the comparison may set DAT_004bb8ac (its volatile pointers).  So for the node
   and the counts after: unchanged when it is not the same; else the count one less and
   the first as it is, or any when the count was 0 (then the node must be the first).
   *first_any gives that; *flag_any the compare flag before any (it is 1 after).  1 when
   there is a before, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern const InvNode *same_expression_target_count __asm__("DAT_004b74e8");
extern int compare_saw_volatile_count __asm__("DAT_004bb8ac");

int inv_count_same_expression(const InvNode *node, int *count, int *first, int *first_any, int *flag_any)
{
  *first_any = 0;
  if ( (*flag_any = inv_ccm_same_expression_marks(node, same_expression_target_count)) && compare_saw_volatile_count != 1 )
    return 0;
  if ( !inv_ccm_same_expression_holds(node, 1, same_expression_target_count) )
    return 1;
  if ( !--*count )
  {
    if ( *first != (int)node )
      return 0;
    *first_any = 1;
  }
  return 1;
}
