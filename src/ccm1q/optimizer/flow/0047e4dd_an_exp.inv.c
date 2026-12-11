/* Inverse of an_exp (0047e4dd), from its code: back from the action's previous (+4) over the
   kinds 5..9, 20, 23..25, 28, 29 to the first of kind 1..3, 26, 27 (the value) or of kind
   4, 10..19, 21, 30 or none (0; another kind the template error).  So the value is read by
   the same walk (inv_an_exp_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_an_exp_holds(const unsigned int *action, const unsigned int *value)
{
  const unsigned int *at;
  for ( at = (const unsigned int *)action[1]; at; at = (const unsigned int *)at[1] )
  {
    int k = ((const unsigned char *)at)[21];
    if ( (k >= 1 && k <= 3) || k == 26 || k == 27 )
      return value == at;
    if ( k == 4 || (k >= 10 && k <= 19) || k == 21 || k == 30 )
      return !value;
    if ( !((k >= 5 && k <= 9) || k == 20 || (k >= 23 && k <= 25) || k == 28 || k == 29) )
      return -1;
  }
  return !value;
}
