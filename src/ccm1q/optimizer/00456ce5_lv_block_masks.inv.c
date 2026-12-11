/* Inverse of lv_block_masks (00456ce5), from its code: the block's variable masks +0x80
   and +0x7c cleared (or made), both accumulated masks cleared; with end kind 7 the last
   statement's uses (+0x1c) left out meanwhile; from the first statement (+0x18) on (+4):
   its masks by statement_owner_masks (its +0x38 the alias classes' owners
   (alias_class_owners: the cache DAT_004b86c8) and the memberships of uses whose +0x20 and
   +0x22 bytes differ, both into the first accumulated mask; its +0x3c those of uses with
   byte +0x21 holding a record index at least DAT_004bd658, without +0x38, into the second),
   the work mask its +0x3c without the first accumulated or-ed into +0x80, its +0x38
   without the second into +0x7c.  So the masks after are read by the same walk (their
   words before any; a mask not given, as a caller's local, not compared): 1, or 0 (-1
   past the model's size). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int bit_masks_lv_block[32] __asm__("DAT_004a1ed0");
extern unsigned int *alias_owner_sets_lv_block[32] __asm__("DAT_004b86c8");
extern unsigned int record_limit_lv_block __asm__("DAT_004bd658");

#define WORDS 4096
static unsigned int first[WORDS], second[WORDS], m80[WORDS], m7c[WORDS], work[WORDS], s38[WORDS], s3c[WORDS], other[WORDS];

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

static int set_bit(unsigned int *set, unsigned int words, unsigned int bit)
{
  if ( bit >> 5 >= words )
    return 0;
  set[bit >> 5] |= bit_masks_lv_block[bit & 31];
  return 1;
}

int inv_lv_block_masks(const unsigned int *block, const unsigned int *first_mask, const unsigned int *second_mask, const unsigned int *work_mask)
{
  const unsigned int *statement, *last = (const unsigned int *)block[7], *use, *chunk;
  unsigned int words = words_of((const unsigned int *)block[32]), w, j;
  if ( words > WORDS || words_of((const unsigned int *)block[31]) != words || (first_mask && words_of(first_mask) != words) || (second_mask && words_of(second_mask) != words)
       || (work_mask && words_of(work_mask) != words) )
    return -1;
  memset(first, 0, 4 * words), memset(second, 0, 4 * words), memset(m80, 0, 4 * words), memset(m7c, 0, 4 * words);
  for ( statement = (const unsigned int *)block[6]; statement; statement = (const unsigned int *)statement[1] )
  {
    if ( words_of((const unsigned int *)statement[14]) != words || words_of((const unsigned int *)statement[15]) != words )
      return -1;
    memset(s38, 0, 4 * words), memset(s3c, 0, 4 * words);
    for ( use = ((const unsigned char *)block)[36] == 7 && statement == last ? 0 : (const unsigned int *)statement[7]; use; use = (const unsigned int *)use[0] )
      if ( use[3] )
      {
        const unsigned int *owners = use[3] < 32 ? alias_owner_sets_lv_block[use[3]] : 0;
        if ( !owners || words_of(owners) != words )
          return 0;
        flatten(owners, other);
        for ( w = 0; w < words; ++w )
          s38[w] |= other[w], first[w] |= other[w];
      }
      else
      {
        const unsigned char *bytes = (const unsigned char *)use;
        unsigned int bit = ((const unsigned int *)use[4])[8];
        if ( bit == 0xffffffffu )
          continue;
        if ( bytes[32] != bytes[34] && !(set_bit(s38, words, bit) && set_bit(first, words, bit)) )
          return 0;
        if ( bytes[33] )
          for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
            for ( j = 0; j < chunk[1]; ++j )
              if ( chunk[2 + j] >= record_limit_lv_block && !set_bit(s3c, words, bit) )
                return 0;
      }
    for ( w = 0; w < words; ++w )
      s3c[w] &= ~s38[w], second[w] |= s3c[w];
    if ( !equal((const unsigned int *)statement[14], s38) || !equal((const unsigned int *)statement[15], s3c) )
      return 0;
    for ( w = 0; w < words; ++w )
      m80[w] |= s3c[w] & ~first[w];
    for ( w = 0; w < words; ++w )
      work[w] = s38[w] & ~second[w], m7c[w] |= work[w];
    if ( !statement[1] && work_mask && !equal(work_mask, work) )
      return 0;
  }
  return equal((const unsigned int *)block[32], m80) && equal((const unsigned int *)block[31], m7c) && (!first_mask || equal(first_mask, first)) && (!second_mask || equal(second_mask, second));
}
