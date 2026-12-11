/* Inverse of record_tail_match (0047dba1), from its code: the extent's block's group
   (tail_match_group of +0x14), a 32-byte copy of the extent (pool_alloc_32) put into the
   group's matches in order (insert_tail_match); the value the copy.  So the copy gives the
   extent's words (but its link word 0) and the group (the first of the block); the place
   before by insert_tail_match's inverse.  1 when so (*group). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *tail_match_groups_record __asm__("DAT_004b9ccc");

int inv_record_tail_match(const unsigned int *match, const unsigned int *extent, const unsigned int **group)
{
  const unsigned int *at, *predecessor;
  for ( at = tail_match_groups_record; at && at[1] != match[5]; at = (const unsigned int *)at[0] )
    ;
  *group = at;
  return at && !memcmp(match + 1, extent + 1, 28) && inv_insert_tail_match((const unsigned char *)at, match, &predecessor);
}
