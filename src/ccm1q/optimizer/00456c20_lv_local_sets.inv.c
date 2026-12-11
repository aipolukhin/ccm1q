/* Inverse of lv_local_sets (00456c20), from its code: the variable set size DAT_004bd640
   padded_size_c of the membership count DAT_004bd64c, three local masks (bv_new), the
   alias owner cache (DAT_004b86c8, 32) cleared, each block's variable masks
   (lv_block_masks, filling the cache by alias_class_owners); the value the last block's
   next (0).  So the state after reads so: the size by inv_padded_size_c's family, every
   block's masks (inv_lv_block_masks, the locals not compared), the cache's entries those
   of the classes the uses name (each made now: inv_alias_class_owners' way 2), the others
   none: 1, or 0 (-1 past a model's size). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int variable_bits_lv_local __asm__("DAT_004bd640");
extern unsigned int membership_count_lv_local __asm__("DAT_004bd64c");
extern unsigned int *alias_owner_sets_lv_local[32] __asm__("DAT_004b86c8");

int inv_lv_local_sets(const unsigned int *first_block, unsigned int value)
{
  const unsigned int *block, *statement, *use;
  unsigned long long low, high;
  unsigned int q, classes = 0;
  int c, got;
  if ( value || !inv_padded_size_c(variable_bits_lv_local, &q, &low, &high) || !inv_padded_size_c_member(membership_count_lv_local, q, low, high) )
    return 0;
  for ( block = first_block; block; block = (const unsigned int *)block[0] )
  {
    if ( (got = inv_lv_block_masks(block, 0, 0, 0)) != 1 )
      return got;
    for ( statement = (const unsigned int *)block[6]; statement; statement = (const unsigned int *)statement[1] )
      if ( !(((const unsigned char *)block)[36] == 7 && statement == (const unsigned int *)block[7]) )
        for ( use = (const unsigned int *)statement[7]; use; use = (const unsigned int *)use[0] )
          if ( use[3] )
          {
            if ( use[3] >= 32 )
              return -1;
            classes |= 1u << use[3];
          }
  }
  for ( c = 0; c < 32; ++c )
    if ( (classes >> c & 1) ? !alias_owner_sets_lv_local[c] || !(inv_alias_class_owners((unsigned int)c, alias_owner_sets_lv_local[c]) & 2) : alias_owner_sets_lv_local[c] != 0 )
      return 0;
  return 1;
}
