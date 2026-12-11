/* Inverse of save_jump_list (00414690), from its code: the list's two words copied into
   the saved pair, the list cleared; the value the list.  So the list before is the saved
   pair now; the saved pair before is lost (any) (inv_save_jump_list: 1 when the list is
   clear and the value it, the list before in before[2]; 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_save_jump_list(const unsigned int *list, const unsigned int *saved, const unsigned int *value, unsigned int *before)
{
  if ( list[0] || list[1] || value != list )
    return 0;
  before[0] = saved[0], before[1] = saved[1];
  return 1;
}
