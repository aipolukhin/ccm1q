/* Inverse of mark_objects_aliasing (004766cf), from its code: along the objects
   (DAT_004b9908, by +0) each one not flagged (+0x21) has, for every cell of its +0x1c
   list (by +0) whose record (+4) has a class (+0x0c), chkalias of the class given and
   that one; one true flags it; the value 0.  So the flags before and the trace of the
   chkalias calls (their values) are a member when the calls are the walk's and each flag
   now is its flag before or a true call's (inv_mark_objects_aliasing_member: 1, or 0);
   chkalias' values are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *object_list_aliasing __asm__("DAT_004b9908");
int inv_mark_objects_aliasing_member(int alias_class, const unsigned char *flags_before, int object_count, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *object, *cell;
  int k = 0, at = 0;
  if ( value )
    return 0;
  for ( object = object_list_aliasing; object; object = (const unsigned int *)object[0], ++k )
  {
    int flagged = 0;
    if ( k == object_count )
      return 0;
    if ( !flags_before[k] )
      for ( cell = (const unsigned int *)object[7]; cell; cell = (const unsigned int *)cell[0] )
      {
        unsigned int second = ((const unsigned int *)cell[1])[3];
        if ( !second )
          continue;
        if ( at >= count || calls[at].kind != INV_DRIVER_ALIAS || calls[at].a != (unsigned int)alias_class || calls[at].b != second )
          return 0;
        flagged |= calls[at++].value != 0;
      }
    if ( ((const unsigned char *)object)[33] != (flags_before[k] || flagged) )
      return 0;
  }
  return k == object_count && at == count;
}
