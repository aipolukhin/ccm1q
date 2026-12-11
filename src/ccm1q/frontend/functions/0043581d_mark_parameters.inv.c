/* Inverse of mark_parameters (0043581d), from its code: from the function type's first
   parameter record (ccm_function_descriptor) each record by next_parameter_record gets
   flag 8 (+8), the walk ended by a record of class 115 (+0x14: the value 115) or none
   (the value next_parameter_record's last, or 0 for no record).  The flags' bit before is
   lost (any).  So the trace of the calls (the descriptor's value, each step's record and
   value) is a member when the walk it gives visits records now flagged, a step after each
   one but the class 115 one, and the value its (inv_mark_parameters_member: 1, or 0).
   The steps' own records are next_parameter_record's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_mark_parameters_member(int set, unsigned int value, const InvDriverCall *calls, int count)
{
  const unsigned int *record;
  unsigned int last;
  int at = 1;
  if ( count < 1 || calls[0].kind != INV_DRIVER_DESCRIPTOR )
    return 0;
  record = (const unsigned int *)calls[0].value, last = calls[0].value;
  while ( record )
  {
    if ( ((record[2] & 8) != 0) != (set != 0) )
      return 0;
    if ( record[5] == 115 )
      return at == count && value == 115;
    if ( at >= count || calls[at].kind != INV_DRIVER_NEXT_PARAMETER )
      return 0;
    record = (const unsigned int *)calls[at].b, last = calls[at].value, ++at;
  }
  return at == count && value == last;
}
