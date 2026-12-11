/* Inverse of set_alignment_ceiling (0045474b), from its code: the ceiling (DAT_004bd60c)
   the request when there is one, else the stack alignment (DAT_004bc810).  So the ceiling
   before is lost (any); the requests giving the ceiling now are it (when not zero) and
   none when it is the stack alignment (inv_set_alignment_ceiling: their count, each in
   requests[2]). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int alignment_ceiling_set __asm__("DAT_004bd60c");
extern int stack_alignment_set __asm__("DAT_004bc810");
int inv_set_alignment_ceiling(int *requests)
{
  int n = 0;
  if ( alignment_ceiling_set )
    requests[n++] = alignment_ceiling_set;
  if ( alignment_ceiling_set == stack_alignment_set )
    requests[n++] = 0;
  return n;
}
