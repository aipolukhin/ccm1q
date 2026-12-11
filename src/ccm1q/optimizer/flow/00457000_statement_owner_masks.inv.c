/* Inverse of statement_owner_masks (00457000), from its code: the statement's masks +0x3c
   and +0x38 cleared (or made); for each use (+0x1c): a class use ORs the class's owners
   (alias_class_owners: its cache) into +0x38 and the first accumulated mask; an owner use of
   a membership (+0x20 of +0x10, not -1) sets it in +0x38 and the first mask when its +0x20
   and +0x22 differ, and in +0x3c when +0x21 is set and a related index is at least
   DAT_004bd658; then +0x3c without +0x38, ORed into the second mask.  So the masks after
   read so; the accumulated masks before have those bits any (inv_statement_owner_masks:
   1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *alias_owner_cache_masks[32] __asm__("DAT_004b86c8");
extern unsigned int related_floor_masks __asm__("DAT_004bd658");

int inv_statement_owner_masks(const unsigned int *statement)
{
  static unsigned int set38[4096], set3c[4096];
  const unsigned int *use, *m;
  int words = 0, k;
  for ( m = (const unsigned int *)statement[14]; m; m = (const unsigned int *)m[0] )
    words += (int)m[1];
  if ( words > 4096 )
    return -1;
  memset(set38, 0, 4u * (unsigned int)words), memset(set3c, 0, 4u * (unsigned int)words);
  for ( use = (const unsigned int *)statement[7]; use; use = (const unsigned int *)use[0] )
  {
    const unsigned char *b = (const unsigned char *)use;
    if ( use[3] )
    {
      unsigned int w;
      if ( use[3] >= 32 || !alias_owner_cache_masks[use[3]] )
        return -1;
      for ( k = 0, m = alias_owner_cache_masks[use[3]]; m; m = (const unsigned int *)m[0] )
        for ( w = 0; w < m[1] && k < words; ++w, ++k )
          set38[k] |= m[2 + w];
    }
    else
    {
      unsigned int bit = ((const unsigned int *)use[4])[8];
      if ( bit == 0xffffffffu || (int)(bit >> 5) >= words )
        continue;
      if ( b[0x20] != b[0x22] )
        set38[bit >> 5] |= 1u << (bit & 31);
      if ( b[0x21] )
      {
        const unsigned int *chunk;
        int j;
        for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
          for ( j = 0; j < (int)chunk[1]; ++j )
            if ( chunk[2 + j] >= related_floor_masks )
              set3c[bit >> 5] |= 1u << (bit & 31);
      }
    }
  }
  for ( k = 0, m = (const unsigned int *)statement[14]; m; m = (const unsigned int *)m[0] )
  {
    unsigned int w;
    for ( w = 0; w < m[1]; ++w, ++k )
      if ( m[2 + w] != set38[k] )
        return 0;
  }
  for ( k = 0, m = (const unsigned int *)statement[15]; m; m = (const unsigned int *)m[0] )
  {
    unsigned int w;
    for ( w = 0; w < m[1]; ++w, ++k )
      if ( m[2 + w] != (set3c[k] & ~set38[k]) )
        return 0;
  }
  return 1;
}
