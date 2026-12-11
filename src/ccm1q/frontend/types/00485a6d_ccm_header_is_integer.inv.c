/* Inverse of ccm_header_is_integer (00485a6d), from its code: 1 for the kinds whose
   integer_kinds entry is nonzero, without derivations; 0 for the other classes. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char integer_kinds_inverse[16] __asm__("DAT_004bb8b0");

unsigned int inv_ccm_header_is_integer(void)
{
  unsigned int mask = 0;
  int kind;
  for ( kind = 0; kind < 16; ++kind )
    if ( integer_kinds_inverse[kind] )
      mask |= 1u << kind;
  return mask;
}
