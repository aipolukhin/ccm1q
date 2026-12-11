/* Inverse of find_member_record (0047b7fc), from its code: from the cursor the member
   records by next_member_record, stopped by none, a record not of class 98 (+0x14), or a
   class 98 one whose name (+0x30) begins as current_function_name (DAT_004be4e0, strncmp
   of DAT_004a2764 bytes); the value the last record when of class 98, else 0.  So the
   trace of the steps (each one's record) is a member when the walk it gives stops at its
   last step by that rule and the value is that rule's (inv_find_member_record_member: 1,
   or 0).  The steps' records are next_member_record's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char current_function_name_member[] __asm__("DAT_004be4e0");
extern unsigned short name_length_member __asm__("DAT_004a2764");
int inv_find_member_record_member(const unsigned int *value, const InvDriverCall *calls, int count)
{
  const unsigned int *record = 0;
  int k;
  for ( k = 0; k < count; ++k )
  {
    if ( calls[k].kind != INV_DRIVER_NEXT_MEMBER )
      return 0;
    record = (const unsigned int *)calls[k].b;
    if ( !record || record[5] != 98 || !strncmp((const char *)(record + 12), current_function_name_member, name_length_member) )
      break;
  }
  if ( k != count - 1 )
    return 0;
  return value == (record && record[5] == 98 ? record : 0);
}
