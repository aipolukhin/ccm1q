/* Inverse of add_member_marked (00453c13), from its code: the member's flag 0x400 (+4) set,
   then add_member.  So the member's bit before any, the chunks before by add_member's ways
   (inv_add_member).  The ways, 0 when the member is not flagged. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_member_marked(const unsigned int *record, const unsigned int *chunk, const unsigned int *member, unsigned char flag)
{
  return (member[1] & 0x400) ? inv_add_member(record, chunk, (unsigned int)member, flag) : 0;
}
