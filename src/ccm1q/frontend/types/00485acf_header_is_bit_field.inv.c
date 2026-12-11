/* Inverse of header_is_bit_field (00485acf), from its code: 1 for kind 0xB without
   derivations (class 11), 0 for the other classes. */
#include "ccm1q_raw.h"
#include "inverse.h"

unsigned int inv_header_is_bit_field(void)
{
  return 1u << 11;
}
