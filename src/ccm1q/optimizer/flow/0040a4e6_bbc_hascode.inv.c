/* Inverse of bbc_hascode (0040a4e6), from its code: along the block's actions to the first
   of kind 1..4 or 21 (the others listed skipped, another kind the template error), the block's
   flag 0x10 (+4) set when there is one, cleared else; the value whether there is.  So the
   value and the flag read so (the flag before any): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bbc_hascode_holds(const unsigned char *block, int value)
{
  const unsigned int *action;
  int code = 0;
  for ( action = *(const unsigned int *const *)(block + 16); !code && action; action = (const unsigned int *)action[0] )
  {
    int k = ((const unsigned char *)action)[21];
    if ( (k >= 1 && k <= 4) || k == 21 )
      code = 1;
    else if ( !((k >= 5 && k <= 20) || (k >= 23 && k <= 30)) )
      return -1;
  }
  return code == (value != 0) && ((block[4] & 0x10) != 0) == code;
}
