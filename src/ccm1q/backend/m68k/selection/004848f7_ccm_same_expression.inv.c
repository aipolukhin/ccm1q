/* Inverse of ccm_same_expression (004848f7), from its code: expressions_equal in mode 0.
   So its equivalence class (inv_expressions_equal_holds, mode 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_same_expression_holds(const InvNode *first, int value, const InvNode *second)
{
  return inv_expressions_equal_holds(first, 0, value, second);
}

int inv_ccm_same_expression_marks(const InvNode *first, const InvNode *second)   /* DAT_004bb8ac set by the call */
{
  return inv_expressions_equal_marks(first, 0, second);
}
