/* Inverse of remove_life (00452bc2), from its code: from the list head (its +0 the first
   cell, +4 the count) along the cells while each has byte +0x14 81 and is not the life,
   the life reached (else the template error) unlinked (its predecessor's +0 its +0), the
   count one less, the value the list.  The life keeps its +0.  So the predecessor is the
   one place from the head whose +0 is the life's +0 now, every cell before it (after the
   head) of byte 81: the list before has the life after it and the count one more
   (inv_remove_life: 1 with *predecessor, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_remove_life(const unsigned int *list, const unsigned int *life, const unsigned int *value, const unsigned int **predecessor)
{
  const unsigned int *at = list;
  if ( value != list )
    return 0;
  for ( ;; )
  {
    if ( at[0] == life[0] )
      break;
    at = (const unsigned int *)at[0];
    if ( !at || ((const unsigned char *)at)[20] != 81 || at == life )
      return 0;
  }
  *predecessor = at;
  return 1;
}
