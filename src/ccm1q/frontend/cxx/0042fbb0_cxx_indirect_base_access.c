/* 0042fbb0 cxx_indirect_base_access (READ: IDA. Walks direct bases to find the requested inherited base record and compute its access.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_find_base_record_access(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, _DWORD *) __asm__("FUN_0042fc43");
extern char __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_getibclacc[] __asm__("s_getibclacc_004a5a38");
int __cdecl cxx_indirect_base_access(int target_base_address, SdsNominalRecordCandidate *owner_class) __asm__("FUN_0042fbb0");

int __cdecl cxx_indirect_base_access(int target_base_address, SdsNominalRecordCandidate *owner_class)
{
  SdsNominalRecordCandidate *base_class;
  int inherited_access;
  SdsNominalRecordCandidate *base_scan;

  base_scan = owner_class;
  inherited_access = 0;
  while ( 1 )
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      break;
    base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_scan->type_header_18);
    if ( cxx_find_base_record_access((SdsNominalRecordCandidate *)target_base_address, base_class, (_DWORD *)&inherited_access) )
      return inherited_access;
  }
  /* The internal diagnostic uses code 0x229 and exits before returning. */
  return ccm_template_error(str_getibclacc);
}
