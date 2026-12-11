/* Inverse of mark_objects_using (0047676a), from its code: along the objects (DAT_004b9908,
   by +0) each one not flagged (+0x21) gets the flag when a cell of its +0x1c list (by +0)
   has a plain record (+4: its +0x0c 0) of the owner (+0x10); the value 0.  So an object's
   flag before is: now 0, 0 (none of its cells such); now 1, 1, or 0 with such a cell
   (the family).  inv_mark_objects_using_member: 1 when the flags before given are of it,
   0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *object_list_using __asm__("DAT_004b9908");
int inv_mark_objects_using_member(const void *owner, const unsigned char *flags_before, int object_count, int value)
{
  const unsigned int *object, *cell;
  int k = 0;
  if ( value )
    return 0;
  for ( object = object_list_using; object; object = (const unsigned int *)object[0], ++k )
  {
    int uses = 0;
    if ( k == object_count )
      return 0;
    for ( cell = (const unsigned int *)object[7]; cell && !uses; cell = (const unsigned int *)cell[0] )
      uses = !((const unsigned int *)cell[1])[3] && (const void *)((const unsigned int *)cell[1])[4] == owner;
    if ( ((const unsigned char *)object)[33] != (flags_before[k] || uses) )
      return 0;
  }
  return k == object_count;
}
