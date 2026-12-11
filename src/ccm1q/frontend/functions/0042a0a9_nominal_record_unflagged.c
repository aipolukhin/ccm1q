/* 0042a0a9 nominal_record_unflagged (READ: true when the nominal record DAT_004bcc74 is set and its +4 word is 0) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");

BOOL nominal_record_unflagged()
{
  return cxx_current_class && !*(_DWORD *)&cxx_current_class->flags_04;
}
