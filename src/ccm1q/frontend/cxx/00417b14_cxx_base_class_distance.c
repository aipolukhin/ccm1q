/* 00417b14 cxx_base_class_distance (READ: IDA. Returns the number of edges on the first discovered path from a class to a requested ancestor, or zero.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
int __cdecl cxx_base_class_distance(SdsNominalRecordCandidate *base_cursor, const SdsNominalRecordCandidate *requested_base) __asm__("FUN_00417b14");

int __cdecl cxx_base_class_distance(SdsNominalRecordCandidate *base_cursor, const SdsNominalRecordCandidate *requested_base)
{
  int nested_distance;
  const SdsNominalRecordCandidate *base_type;

  while ( 1 )
  {
    base_cursor = next_base_class_record(base_cursor);
    if ( !base_cursor )
      break;
    base_type = (const SdsNominalRecordCandidate *)ccm_function_descriptor(&base_cursor->type_header_18);
    if ( requested_base == base_type )
      return 1;
    nested_distance = cxx_base_class_distance((SdsNominalRecordCandidate *)base_type, requested_base);
    if ( nested_distance )
      return nested_distance + 1;
  }
  return 0;
}
