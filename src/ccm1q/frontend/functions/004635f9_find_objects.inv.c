/* Inverse of find_objects (004635f9), from its code: along the blocks (by +0) and their
   items (+0x18, by +4) find_obj_an of the block and the item's action (+0x10), the value
   the largest of 32 and theirs; under opt_5b the dump 00472f20 (not followed, -1).  So
   the trace of the find_obj_an calls with their values is a member when it is the walk's
   and the value its largest (inv_find_objects_member: 1, or 0).  The calls' effects are
   find_obj_an's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_5b_find_objects __asm__("DAT_004be69b");
int inv_find_objects_member(const unsigned int *first, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *block, *item;
  int at = 0, largest = 32;
  if ( opt_5b_find_objects )
    return -1;
  for ( block = first; block; block = (const unsigned int *)block[0] )
    for ( item = (const unsigned int *)block[6]; item; item = (const unsigned int *)item[1] )
    {
      if ( at >= count || calls[at].kind != INV_DRIVER_OBJ_AN || calls[at].a != (unsigned int)block || calls[at].b != item[4] )
        return 0;
      if ( (int)calls[at].value > largest )
        largest = (int)calls[at].value;
      ++at;
    }
  return at == count && value == largest;
}
