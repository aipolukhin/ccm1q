/* Inverse of set_alignment_floor (00454772), from its code: the floor (DAT_004bd594) the
   request when there is one, else the default DAT_004ae818.  So the floor before is lost
   (any); the requests giving the floor now are it (when not zero) and none when it is the
   default (inv_set_alignment_floor: their count, each in requests[2]). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int alignment_floor_set __asm__("DAT_004bd594");
extern int default_alignment_floor_set __asm__("DAT_004ae818");
int inv_set_alignment_floor(int *requests)
{
  int n = 0;
  if ( alignment_floor_set )
    requests[n++] = alignment_floor_set;
  if ( alignment_floor_set == default_alignment_floor_set )
    requests[n++] = 0;
  return n;
}
