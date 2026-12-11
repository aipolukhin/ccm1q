/* Inverse of header_is_void (00485a2e), from its code: 1 for kind 1 without derivations
   (class 1), 0 for the other classes. */
#include "ccm1q_raw.h"
#include "inverse.h"

unsigned int inv_header_is_void(void)
{
  return 1u << 1;
}
