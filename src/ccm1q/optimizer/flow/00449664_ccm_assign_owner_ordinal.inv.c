/* Inverse of ccm_assign_owner_ordinal (00449664), from its code: an owner's ordinal
   (+0x1c) when set; at the limit (the count DAT_004bd660 plus one reaching DAT_004b8600)
   -1; else the owner appended to the list DAT_004b8618, pushed on the scope list
   (DAT_004bd650: its word 0 the head before) and the count the value, one more after.  So
   the value gives, by ways: (1) the ordinal; (2) -1 at the limit; (4) appended (the list's
   last entry, the scope head the owner, *head_before its word 0, the count before the
   value).  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int ordinal_list_owner[2] __asm__("DAT_004b8618");
extern unsigned int ordinal_count_owner __asm__("DAT_004bd660");
extern unsigned int ordinal_limit_owner __asm__("DAT_004b8600");
extern unsigned int *scope_owner_list_ordinal __asm__("DAT_004bd650");

int inv_ccm_assign_owner_ordinal(const unsigned int *owner, int value, const unsigned int **head_before)
{
  const unsigned char *predecessor;
  int ways = 0;
  *head_before = (const unsigned int *)owner[0];
  if ( owner[7] != 0xffffffffu )
    return (int)owner[7] == value;
  if ( value == -1 && ordinal_count_owner + 1 >= ordinal_limit_owner )
    ways |= 2;
  if ( ordinal_count_owner == (unsigned int)value + 1 && scope_owner_list_ordinal == owner && inv_append_index_entry(ordinal_list_owner, (unsigned int)owner, &predecessor) )
    ways |= 4;
  return ways;
}
