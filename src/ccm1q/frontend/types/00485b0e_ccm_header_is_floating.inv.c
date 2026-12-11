/* Inverse of ccm_header_is_floating (00485b0e), from its code: 1 for the kinds 6, 7, 8
   without derivations (classes 6..8), 0 for the other classes. */
#include "ccm1q_raw.h"
#include "inverse.h"

unsigned int inv_ccm_header_is_floating(void)
{
  return 1u << 6 | 1u << 7 | 1u << 8;
}
