/* Inverse of mark_objects_of_item (0047660c), from its code: for an item with +4, or whose
   block (+0x0c) does not start with kind 7 (+0x24), along its uses (+0x1c, by +0): a class
   use (+0x0c) counted (+0x26 or +0x27) marks the objects aliasing its class
   (mark_objects_aliasing), a plain one counted (+0x21) those using its owner (+0x10)
   (mark_objects_using); the value 0 then, else the block.  So the trace of those calls is
   a member when it is the walk's and the value its (inv_mark_objects_of_item_member: 1, or
   0); the calls' effects are their inverses'. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_mark_objects_of_item_member(const unsigned int *item, unsigned int value, const InvDriverCall *calls, int count)
{
  const unsigned int *use;
  int at = 0;
  if ( !item[1] && ((const unsigned char *)item[3])[36] == 7 )
    return !count && value == item[3];
  for ( use = (const unsigned int *)item[7]; use; use = (const unsigned int *)use[0] )
    if ( use[3] )
    {
      if ( ((const unsigned char *)use)[38] || ((const unsigned char *)use)[39] )
      {
        if ( at >= count || calls[at].kind != INV_DRIVER_MARK_ALIASING || calls[at].a != use[3] )
          return 0;
        ++at;
      }
    }
    else if ( ((const unsigned char *)use)[33] )
    {
      if ( at >= count || calls[at].kind != INV_DRIVER_MARK_USING || calls[at].a != use[4] )
        return 0;
      ++at;
    }
  return at == count && value == 0;
}
