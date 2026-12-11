/* Inverse of append_allocation (00402c33), from its code: the binding's link (+0x10) 0, the
   tail's link it (or the head when there was no tail: DAT_004b7090), the tail it
   (DAT_004b7098).  So with the binding the tail after and its link 0: the tail before is
   none (the head the binding: its value before any) or its predecessor on the list (its
   link before any).  1, or 0 when the state is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *allocation_head_append __asm__("DAT_004b7090");
extern unsigned char *allocation_tail_append __asm__("DAT_004b7098");

int inv_append_allocation(const unsigned char *binding, const unsigned char **predecessor, int *tail_none)
{
  const unsigned char *link;
  *predecessor = 0, *tail_none = 0;
  if ( allocation_tail_append != binding || *(const unsigned int *)(binding + 16) )
    return 0;
  if ( allocation_head_append == binding )
    *tail_none = 1;
  for ( link = allocation_head_append; link && link != binding; link = *(const unsigned char *const *)(link + 16) )
    if ( *(const unsigned char *const *)(link + 16) == binding )
      *predecessor = link;
  return *tail_none || *predecessor;
}
