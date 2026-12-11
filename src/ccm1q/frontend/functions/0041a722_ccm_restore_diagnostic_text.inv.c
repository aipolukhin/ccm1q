/* Inverse of ccm_restore_diagnostic_text (0041a722), from its code: the saved text copied
   into the destination (strcpy) and then released (backend_release_operand_text: freed or
   marked unused).  So the destination's bytes before (up to the copy's end) are lost, the
   text saved is the destination's string now (inv_ccm_restore_diagnostic_text_holds: 1
   when the saved text before is it, 0 not); the release is its own. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_ccm_restore_diagnostic_text_holds(const char *destination, const char *saved_before)
{
  return strcmp(destination, saved_before) == 0;
}
