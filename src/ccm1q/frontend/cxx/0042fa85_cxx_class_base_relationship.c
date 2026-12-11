/* 0042fa85 cxx_class_base_relationship (READ: IDA. Follows base records and reports 0 for no match, 1 for a matching direct-base edge or 2 when that edge is virtual.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
int __cdecl cxx_class_base_relationship(int target_class, SdsNominalRecordCandidate *base_scan) __asm__("FUN_0042fa85");

int __cdecl cxx_class_base_relationship(int target_class, SdsNominalRecordCandidate *base_scan)
{
  int relationship;
  unsigned int base_class_address;

  while ( 1 )
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      return 0;
    base_class_address = ccm_function_descriptor(&base_scan->type_header_18);
    if ( base_class_address == target_class )
      break;
    relationship = cxx_class_base_relationship(target_class, (SdsNominalRecordCandidate *)base_class_address);
    if ( relationship )
      return relationship;
  }
  if ( (base_scan->flags_08 & 0x2000000) != 0 )
    return 2;
  else
    return 1;
}
