/* Inverse of rd_block_masks (0046d0d4), from its code: the block's record masks +0x6c and
   +0x70 cleared (or made), the accumulated mask cleared; with end kind 7 the last
   statement's uses (+0x1c) left out meanwhile; from the last statement (+0x1c) back (+8):
   its masks by statement_record_masks (its +0x28 the uses' related indices, its +0x2c the
   owners' bitmaps without them, each use's into the accumulated mask and the owners'
   into +0x70), the work mask its +0x28 without the accumulated, or-ed into +0x6c; at the
   end +0x70 without +0x6c.  So the masks after are read by the same walk (their words
   before any; a mask not given, as a caller's local, not compared): 1, or 0 (-1 past the
   model's size). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int bit_masks_rd_block[32] __asm__("DAT_004a1ed0");

#define WORDS 4096
static unsigned int acc[WORDS], m6c[WORDS], m70[WORDS], work[WORDS], s28[WORDS], s2c[WORDS], other[WORDS];

static unsigned int words_of(const unsigned int *vector)
{
  unsigned int n = 0;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    n += vector[1];
  return n;
}

static void flatten(const unsigned int *vector, unsigned int *flat)
{
  for ( ; vector; flat += vector[1], vector = (const unsigned int *)vector[0] )
    memcpy(flat, vector + 2, 4 * vector[1]);
}

static int equal(const unsigned int *vector, const unsigned int *flat)
{
  for ( ; vector; flat += vector[1], vector = (const unsigned int *)vector[0] )
    if ( memcmp(flat, vector + 2, 4 * vector[1]) )
      return 0;
  return 1;
}

static int set_bit(unsigned int *set, unsigned int words, unsigned int bit, int value)
{
  if ( bit >> 5 >= words )
    return 0;
  if ( value )
    set[bit >> 5] |= bit_masks_rd_block[bit & 31];
  else
    set[bit >> 5] &= ~bit_masks_rd_block[bit & 31];
  return 1;
}

int inv_rd_block_masks(const unsigned int *block, const unsigned int *accumulated, const unsigned int *work_mask)
{
  const unsigned int *statement, *last = (const unsigned int *)block[7], *use, *chunk;
  unsigned int words = words_of((const unsigned int *)block[27]), w, j;
  int any = 0;
  if ( words > WORDS || words_of((const unsigned int *)block[28]) != words || (accumulated && words_of(accumulated) != words) || (work_mask && words_of(work_mask) != words) )
    return -1;
  memset(acc, 0, 4 * words), memset(m6c, 0, 4 * words), memset(m70, 0, 4 * words);
  for ( statement = last; statement; statement = (const unsigned int *)statement[2] )
  {
    if ( words_of((const unsigned int *)statement[10]) != words || words_of((const unsigned int *)statement[11]) != words )
      return -1;
    memset(s28, 0, 4 * words), memset(s2c, 0, 4 * words);
    for ( use = ((const unsigned char *)block)[36] == 7 && statement == last ? 0 : (const unsigned int *)statement[7]; use; use = (const unsigned int *)use[0] )
      if ( !use[3] && use[7] )
      {
        const unsigned int *source = (const unsigned int *)((const unsigned int *)use[4])[21];
        for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
          for ( j = 0; j < chunk[1]; ++j )
            if ( !set_bit(s28, words, chunk[2 + j], 1) )
              return 0;
        if ( words_of(source) != words )
          return 0;
        flatten(source, other);
        for ( w = 0; w < words; ++w )
          m70[w] |= other[w], s2c[w] |= other[w];
        for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
          for ( j = 0; j < chunk[1]; ++j )
            set_bit(s2c, words, chunk[2 + j], 0);
        for ( w = 0; w < words; ++w )
          acc[w] |= s2c[w];
      }
    if ( !equal((const unsigned int *)statement[10], s28) || !equal((const unsigned int *)statement[11], s2c) )
      return 0;
    for ( w = 0; w < words; ++w )
      work[w] = s28[w] & ~acc[w], m6c[w] |= work[w];
    any = 1;
  }
  for ( w = 0; w < words; ++w )
    m70[w] &= ~m6c[w];
  return equal((const unsigned int *)block[27], m6c) && equal((const unsigned int *)block[28], m70) && (!accumulated || equal(accumulated, acc)) && (!any || !work_mask || equal(work_mask, work));
}
