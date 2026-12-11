/* Inverse of ccm_header_mode_word (004857d4), from its code: the payload word of the
   index's table entry.  So the value goes back into it. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_ccm_header_mode_word(InvType *header, unsigned int value)
{
  ((unsigned int *)header->derivation_table)[2 * header->derivation_index + 1] = value;
}
