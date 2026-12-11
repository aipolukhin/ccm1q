/* Inverse of statement_record_masks (0046d226), from its code: the statement's masks +0x28
   and +0x2c cleared (or made); for each use (+0x1c) without a class and with related
   chunks (+0x1c): their indices set in +0x28; the owner's bitmap (+0x54) ORed into the
   block mask and into +0x2c, the indices cleared there; +0x2c ORed into the accumulated
   mask.  So the masks after read so; the block and accumulated masks before have the ORed
   bits any (inv_statement_record_masks: 1, or 0; the masks' words before any). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_statement_record_masks(const unsigned int *statement)
{
  static unsigned int set28[4096], set2c[4096];
  const unsigned int *use, *chunk, *m;
  int words = 0, k;
  for ( m = (const unsigned int *)statement[10]; m; m = (const unsigned int *)m[0] )
    words += (int)m[1];
  if ( words > 4096 )
    return -1;
  memset(set28, 0, 4u * (unsigned int)words), memset(set2c, 0, 4u * (unsigned int)words);
  for ( use = (const unsigned int *)statement[7]; use; use = (const unsigned int *)use[0] )
    if ( !use[3] && use[7] )
    {
      const unsigned int *source = (const unsigned int *)((const unsigned int *)use[4])[21];
      unsigned int w, j;
      for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
        for ( j = 0; j < chunk[1]; ++j )
          if ( (int)(chunk[2 + j] >> 5) < words )
            set28[chunk[2 + j] >> 5] |= 1u << (chunk[2 + j] & 31);
      for ( k = 0, m = source; m; m = (const unsigned int *)m[0] )
        for ( w = 0; w < m[1] && k < words; ++w, ++k )
          set2c[k] |= m[2 + w];
      for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
        for ( j = 0; j < chunk[1]; ++j )
          if ( (int)(chunk[2 + j] >> 5) < words )
            set2c[chunk[2 + j] >> 5] &= ~(1u << (chunk[2 + j] & 31));
    }
  for ( k = 0, m = (const unsigned int *)statement[10]; m; m = (const unsigned int *)m[0] )
  {
    unsigned int w;
    for ( w = 0; w < m[1]; ++w, ++k )
      if ( m[2 + w] != set28[k] )
        return 0;
  }
  for ( k = 0, m = (const unsigned int *)statement[11]; m; m = (const unsigned int *)m[0] )
  {
    unsigned int w;
    for ( w = 0; w < m[1]; ++w, ++k )
      if ( m[2 + w] != set2c[k] )
        return 0;
  }
  return 1;
}
