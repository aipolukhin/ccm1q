/* 0047d34b cxx_function_signature_text (READ: IDA. Returns the operator spelling or the signature suffix following the saved member marker.) */
#include "ccm1q_raw.h"
extern char str_operator[] __asm__("s_operator_004ae66c");
char *__cdecl cxx_function_signature_text(SdsNominalRecordCandidate *function_record) __asm__("FUN_0047d34b");

char *__cdecl cxx_function_signature_text(SdsNominalRecordCandidate *function_record)
{
  if ( (function_record->flags_06 & 0x10) != 0 )
    return str_operator;
  if ( (function_record->flags_06 & 4) != 0 )
    return (char *)function_record + 0x31;
  return (char *)function_record + 0x32;
}
