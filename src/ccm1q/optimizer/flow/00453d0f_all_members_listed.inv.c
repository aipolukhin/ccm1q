/* Inverse of all_members_listed (00453d0f), from its code: the block on the list (+0x88)
   of the record's head member (+0x0c) and of every member of its chunks (+0x10, by word 0,
   a signed count +4, the members from +8) (list_contains).  So the value is read by the
   same tests (inv_all_members_listed_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_all_members_listed_holds(const void *block, const unsigned int *record, int value)
{
  const unsigned int *chunk;
  int j;
  if ( inv_list_contains_holds(block, (const unsigned int *)record[3], 1) != 1 )
    return value == 0;
  for ( chunk = (const unsigned int *)record[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      if ( inv_list_contains_holds(block, (const unsigned int *)chunk[2 + j], 1) != 1 )
        return value == 0;
  return value == 1;
}
