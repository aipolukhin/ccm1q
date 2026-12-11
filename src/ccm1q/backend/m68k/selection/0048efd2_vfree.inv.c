/* Inverse of vfree (0048efd2), from its code: for an address the space's page holding it
   (a page's base the first word of its page table entry, page_bytes = unit bytes * units)
   is found and the cursor gets the page (low half) and the offset under the space's mask
   (high half), the unit (the offset shifted by the space's shift, a byte; the next byte
   0, the upper half of that word not set: any), and the slot (the page entry + 4 * unit);
   address 0 gives the cursor 0, 0 and the first page entry.  So the cursor gives the
   address base + (unit << shift | offset) — the offset bits under the mask, the unit
   above the shift (when the mask is the shift's low bits: the space's layout) — and also
   0 for the cursor of page 0's base: their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_vfree(const unsigned char *space, unsigned int *addresses)
{
  const unsigned int *cursor = (const unsigned int *)(space + 20);
  unsigned int page = cursor[0] & 0xffff, offset = cursor[0] >> 16, unit = cursor[1] & 0xff;
  unsigned int **page_table = *(unsigned int ***)(space + 32), base;
  int n = 0;
  if ( page >= *(const unsigned short *)(space + 10) || (cursor[1] & 0xff00) )
    return 0;
  base = *page_table[page];
  if ( cursor[2] != (unsigned int)page_table[page] + 4 * unit || (offset & ~(unsigned int)*(const unsigned short *)(space + 6)) )
    return 0;
  {
    unsigned int address = base + (unit << space[2] | offset), page_bytes = space[8] * (unsigned int)*(const unsigned short *)(space + 12), k;
    for ( k = 0; k < page; ++k )
      if ( *page_table[k] <= address && *page_table[k] + page_bytes > address )
        return 0;   /* (an earlier page holds it: the scan stops there) */
    if ( !(address >= base && address < base + page_bytes) || ((address - base) >> space[2] & 0xff) != unit
         || ((address - base) & *(const unsigned short *)(space + 6)) != offset )
      return 0;
    addresses[n++] = address;
  }
  if ( !page && !unit && !offset && base )
    addresses[n++] = 0;
  return n;
}
