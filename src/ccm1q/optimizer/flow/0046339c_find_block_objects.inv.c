/* Inverse of find_block_objects (0046339c), from its code: along the block's actions (+0x10,
   by word 0) each of a kind other than 30 with an item (+0xc) has its objects found
   (find_obj_an); the value 0.  find_obj_an changes neither the actions' kinds, items nor
   links.  So the calls made are read off the state after (calls[]: those actions in order;
   their effects find_obj_an's inverse's): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_find_block_objects(const unsigned char *block, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *action;
  int k = 0;
  if ( value )
    return 0;
  for ( action = *(const unsigned int *const *)(block + 16); action; action = (const unsigned int *)action[0] )
    if ( ((const unsigned char *)action)[21] != 30 && action[3] )
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_OBJ_AN || calls[k].a != (unsigned int)block || calls[k].b != (unsigned int)action )
        return 0;
      ++k;
    }
  return k == count;
}
