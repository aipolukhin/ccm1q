/* Inverse of rd_local_sets (0046cfa0), from its code: the record set size DAT_004bd664
   padded_size_a of the record count DAT_004bd644; each scope owner (DAT_004bd650, by word
   0) with related records (+0x50) gets its mask +0x54 (bv_new when missing) with the
   indices (+4) of those of status 0 (+0x14 byte) set (the mask not cleared); two local
   masks, each block's record masks (rd_block_masks); the value the last block's next (0).
   So the state after reads so: the size by inv_padded_size_a's family, each such mask
   holding those indices (the mask before any between it without them and it, or none:
   made, then just them), every block's masks (inv_rd_block_masks, the locals not
   compared): 1, or 0 (-1 past a model's size). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int record_bits_rd_local __asm__("DAT_004bd664");
extern unsigned int record_count_rd_local __asm__("DAT_004bd644");
extern unsigned int *scope_owners_rd_local __asm__("DAT_004bd650");
extern unsigned int bit_masks_rd_local[32] __asm__("DAT_004a1ed0");

/* the bit set in the vector (chunks of words) */
static int has_bit(const unsigned int *vector, unsigned int bit)
{
  unsigned int word = bit >> 5;
  for ( ; vector && vector[1] <= word; vector = (const unsigned int *)vector[0] )
    word -= vector[1];
  return vector && (vector[2 + word] & bit_masks_rd_local[bit & 31]) != 0;
}

int inv_rd_local_sets(const unsigned int *first_block, unsigned int value)
{
  const unsigned int *owner, *record, *block;
  unsigned long long low, high;
  unsigned int q;
  int got, depth = 0;
  if ( value || !inv_padded_size_a(record_bits_rd_local, &q, &low, &high) || !inv_padded_size_a_member(record_count_rd_local, q, low, high) )
    return 0;
  for ( owner = scope_owners_rd_local; owner; owner = (const unsigned int *)owner[0] )
  {
    if ( ++depth > 1 << 20 )
      return -1;
    if ( !owner[20] )
      continue;
    if ( !owner[21] )
      return 0;
    for ( record = (const unsigned int *)owner[20]; record; record = (const unsigned int *)record[0] )
      if ( !((const unsigned char *)record)[20] && !has_bit((const unsigned int *)owner[21], record[1]) )
        return 0;
  }
  for ( block = first_block; block; block = (const unsigned int *)block[0] )
    if ( (got = inv_rd_block_masks(block, 0, 0)) != 1 )
      return got;
  return 1;
}
