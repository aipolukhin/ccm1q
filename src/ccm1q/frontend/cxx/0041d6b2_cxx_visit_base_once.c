/* 0041d6b2 cxx_visit_base_once (READ: IDA. Tests the 64-entry base class visitation array. Returns a one-based index for a visited class and appends an unseen class.) */
#include "ccm1q_raw.h"
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_maxbases[] __asm__("s_maxbases_004a4410");
int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");

int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count)
{
  for ( int index = 0; index < *count; ++index )
  {
    if ( visited[index] == base )
      return index + 1;
  }
  if ( *count >= 64 )
    ccm_template_error(str_maxbases);
  else
    visited[(*count)++] = base;
  return 0;
}
