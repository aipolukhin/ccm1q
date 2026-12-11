/* Inverse of restore_jump_list (004146be), from its code: the two words of the saved list
   copied over the list; the value the second.  So the list before is lost (any); now the
   saved words and the value the second (inv_restore_jump_list_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_restore_jump_list_holds(const unsigned int *list, const unsigned int *saved, unsigned int value)
{
  return list[0] == saved[0] && list[1] == saved[1] && value == saved[1];
}
