/* Inverse of fold_expressions_all (004431d0), from its code: fold_expressions of the blocks,
   the mode and the changed word with uses allowed (1); its value.  So the trace (that one
   call's record) gives the value (inv_fold_expressions_all_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_fold_expressions_all_member(const void *block_list, int fold_mode, const void *changed_word, int value, const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_FOLD_EXPRESSIONS && calls[0].a == (unsigned int)block_list && calls[0].b == (unsigned int)fold_mode
         && calls[0].c == (unsigned int)changed_word && calls[0].d == 1 && (int)calls[0].value == value;
}
