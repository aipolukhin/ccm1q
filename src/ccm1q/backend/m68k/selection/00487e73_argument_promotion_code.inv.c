/* Inverse of argument_promotion_code (00487e73), from its code: arithmetic_conversion_code
   of the header with itself, 6 made 7.  So a code gives the conversions: 7 from 6 and 7,
   6 from none, the others from themselves. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_argument_promotion_code(int code, InvValueSet *conversions)
{
  conversions->except = 0, conversions->count = 0;
  if ( code == 6 )
    return;
  if ( code == 7 )
    conversions->value[conversions->count++] = 6;
  conversions->value[conversions->count++] = code;
}
