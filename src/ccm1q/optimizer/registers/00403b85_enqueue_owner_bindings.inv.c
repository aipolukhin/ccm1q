/* Inverse of enqueue_owner_bindings (00403b85), from its code: for each owner of the scope
   list (DAT_004bd650): unplaced (+0x20 -1, flags +0x14 without 0x24) its descriptor
   (+0x24, when its +9 has bits 3) gets the bit 0x20000 (+8); placed with bindings (+0x5c
   or +0x58), its descriptor gets it; then each of its bindings (+0x5c, then +0x58: chains
   by +4) without a placement (+0x20 0) prepended to the cost order (ccm1q_cost_prepend
   without a slot: the head DAT_004b7094).  So the cost order after starts with those
   bindings in the reverse order of the walk (the first's backlink 0, each next's the one
   before); the head before is the one after them (its backlink before any), the
   descriptors' bit before any where it was set (*marked: their number).  The number of
   bindings prepended (*head_before), or -1 when the state is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *scope_owner_list_enqueue __asm__("DAT_004bd650");
extern unsigned int *cost_head_enqueue __asm__("DAT_004b7094");

int inv_enqueue_owner_bindings(const unsigned int **head_before, int *marked)
{
  static const unsigned int *order[65536];
  const unsigned char *owner;
  const unsigned int *at = cost_head_enqueue;
  int m = 0, chain, i;
  *marked = 0, *head_before = 0;
  for ( owner = scope_owner_list_enqueue; owner; owner = *(const unsigned char *const *)owner )
  {
    const unsigned char *descriptor = *(const unsigned char *const *)(owner + 36);
    int mark = *(const int *)(owner + 32) == -1 && !(owner[20] & 0x24) ? descriptor && (descriptor[9] & 3)
                                                                         : *(const unsigned int *)(owner + 92) || *(const unsigned int *)(owner + 88);
    if ( mark && (++*marked, !(*(const unsigned int *)(descriptor + 8) & 0x20000)) )
      return -1;
    for ( chain = 92; chain >= 88; chain -= 4 )
    {
      const unsigned int *binding;
      for ( binding = *(const unsigned int *const *)(owner + chain); binding; binding = (const unsigned int *)binding[1] )
        if ( !binding[8] )
        {
          if ( m == 65536 )
            return -1;
          order[m++] = binding;
        }
    }
  }
  for ( i = m - 1; i >= 0; at = (const unsigned int *)at[0], --i )
    if ( at != order[i] || at[5] != (i == m - 1 ? 0u : (unsigned int)order[i + 1]) )
      return -1;
  if ( m && at && at[5] != (unsigned int)order[0] )
    return -1;
  *head_before = at;
  return m;
}
