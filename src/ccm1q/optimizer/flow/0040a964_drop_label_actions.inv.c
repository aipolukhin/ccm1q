/* Inverse of drop_label_actions (0040a964), from its code: along the owner's actions each
   label (kind 5) of a class-20 symbol flags it 8 (+8) and is unlinked (unlink_action); of
   another symbol its +0x12 halfword 0.  So the list before is a member when the walk made
   again on it (inv_drop_label_actions_member: the actions before in order) leaves the list
   now, the class-20 symbols flagged, the others' halfword 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_drop_label_actions_member(const unsigned char *owner, const unsigned int *const *before, int count)
{
  const unsigned int *at = *(const unsigned int *const *)(owner + 16);
  int k;
  for ( k = 0; k < count; ++k )
  {
    const unsigned int *action = before[k];
    const unsigned char *symbol = (const unsigned char *)action[6];
    if ( ((const unsigned char *)action)[21] == 5 && symbol[20] == 20 )
    {
      if ( !(*(const unsigned int *)(symbol + 8) & 8) )
        return 0;
      continue;   /* (unlinked) */
    }
    if ( ((const unsigned char *)action)[21] == 5 && *(const unsigned short *)(symbol + 18) )
      return 0;
    if ( at != action )
      return 0;
    at = (const unsigned int *)at[0];
  }
  return !at;
}
