/* Inverse of insert_tail_match (0047dd02), from its code: the match put into the group's
   list (+8, by word 0) after every one not above it (count +4 lower, or equal with +0x10
   not above) and before the first above it.  So the list after gives the list before: the
   match out (*predecessor the one before it); its link word before any.  1 when its place
   is that one. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int not_above(const unsigned int *scan, const unsigned int *match)
{
  return scan[1] <= match[1] && (scan[1] != match[1] || scan[4] <= match[4]);
}

int inv_insert_tail_match(const unsigned char *group, const unsigned int *match, const unsigned int **predecessor)
{
  const unsigned int *at, *before = 0;
  for ( at = *(const unsigned int *const *)(group + 8); at && at != match; before = at, at = (const unsigned int *)at[0] )
    if ( !not_above(at, match) )
      return 0;
  *predecessor = before;
  return at == match && (!match[0] || !not_above((const unsigned int *)match[0], match));
}
