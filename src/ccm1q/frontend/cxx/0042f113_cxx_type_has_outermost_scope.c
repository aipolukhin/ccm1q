/* 0042f113 cxx_type_has_outermost_scope (READ: IDA. Resolves nested class owners and matches the outermost class against the first active scope entry.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **, SdsNominalRecordCandidate **) __asm__("FUN_00486f3a");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_004857aa");
int __cdecl cxx_type_has_outermost_scope(SdsNominalRecordCandidate *descriptor, const SdsClassLookupState *scope) __asm__("FUN_0042f113");

int __cdecl cxx_type_has_outermost_scope(SdsNominalRecordCandidate *descriptor, const SdsClassLookupState *scope)
{
  if ( !scope->depth )
    return 0;
  while ( descriptor->flags_08 & 0x2000u )
  {
    SdsNominalRecordCandidate *cursor = descriptor;
    int end_class = descriptor->record_class_14 == 't' ? 'u' : 'w';
    do
      next_member_record(&cursor, &cursor);
    while ( cursor && cursor->record_class_14 != end_class );

    if ( !cursor || !cursor->type_header_18.kind_qualifiers || !scope->depth )
      return 0;
    descriptor = (SdsNominalRecordCandidate *)ccm_function_descriptor(&cursor->type_header_18);
  }
  return scope->scopes[0] == descriptor;
}
