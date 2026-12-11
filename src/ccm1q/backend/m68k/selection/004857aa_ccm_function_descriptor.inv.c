/* Inverse of ccm_function_descriptor (004857aa), from its code: the payload word of the
   index's table entry.  So the value goes back into it. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_ccm_function_descriptor(InvType *header, unsigned int value)
{
  ((unsigned int *)header->derivation_table)[2 * header->derivation_index + 1] = value;
}
