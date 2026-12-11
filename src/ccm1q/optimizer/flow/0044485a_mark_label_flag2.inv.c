/* Inverse of mark_label_flag2 (0044485a), from its code: along the actions from the
   handle's boundary slot (+0x10, the action it holds) to the first of kind 23 or a label
   (5) whose symbol's +0x12 halfword is nonzero: that label flagged 2 (+0x14) and the block
   flagged 0x10000 (+4), the value the block; else (kind 23, none) the action reached or
   its next word.  So the walk read again (the flag bits not stopping it) gives the value;
   the label's and the block's bits before any.  1 when the state is the value's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_mark_label_flag2_holds(const unsigned int *block, const unsigned char *handle, const void *value)
{
  const unsigned int *at;
  for ( at = **(const unsigned int *const *const *)(handle + 16); at; at = (const unsigned int *)at[0] )
  {
    if ( ((const unsigned char *)at)[21] == 23 )
      return value == at;
    if ( ((const unsigned char *)at)[21] == 5 && *(const unsigned short *)((const unsigned char *)at[6] + 18) )
      return value == block && (((const unsigned char *)at)[20] & 2) && (block[1] & 0x10000);
  }
  return !value;
}
