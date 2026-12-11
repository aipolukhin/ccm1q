/* 0042fc43 cxx_find_base_record_access (READ: IDA. Searches the base graph by base record identity and updates inherited access on the path back, with private access taking precedence.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
int __cdecl cxx_find_base_record_access(SdsNominalRecordCandidate *target_base, SdsNominalRecordCandidate *base_scan, _DWORD *access_out) __asm__("FUN_0042fc43");

int __cdecl cxx_find_base_record_access(SdsNominalRecordCandidate *target_base, SdsNominalRecordCandidate *base_scan, _DWORD *access_out)
{
  unsigned int base_class_address;

  do
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      return 0;
    if ( base_scan == target_base )
      break;
    base_class_address = ccm_function_descriptor(&base_scan->type_header_18);
  }
  while ( !cxx_find_base_record_access(target_base, (SdsNominalRecordCandidate *)base_class_address, access_out) );
  if ( *access_out != -1 && (base_scan->flags_08 & 0x1800) != 0 )
  {
    if ( (base_scan->flags_08 & 0x800) != 0 )
      *access_out = -1;
    else
      *access_out = 1;
  }
  return 1;
}
