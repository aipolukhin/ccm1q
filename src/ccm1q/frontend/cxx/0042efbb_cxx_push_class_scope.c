/* 0042efbb cxx_push_class_scope (READ: IDA. Appends enclosing classes recursively, then writes the class pointer to a 16-entry scope list with a signed count and entries at offset 4.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_maximum_number_of_class_qualifie[] __asm__("s_maximum_number_of_class_qualifie_004a53a8");
void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");

void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record)
{
  __int16 *scope_count = lookup_state;
  SdsNominalRecordCandidate **scopes = (SdsNominalRecordCandidate **)((char *)lookup_state + 4);
  SdsNominalRecordCandidate *enclosing_class;
  int closing_record_class;
  SdsNominalRecordCandidate *end_record;
  SdsNominalRecordCandidate *record_scan;

  if ( (class_record->flags_08 & 0x2000) != 0 )
  {
    record_scan = class_record;
    closing_record_class = class_record->record_class_14 == 't' ? 'u' : 'w';
    do
      next_member_record(&record_scan, &record_scan);
    while ( record_scan && record_scan->record_class_14 != closing_record_class );
    if ( record_scan )
    {
      end_record = record_scan;
      if ( record_scan->type_header_18.kind_qualifiers )
      {
        if ( !*scope_count
          || (record_scan = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record_scan->type_header_18),
              scopes[*scope_count - 1] != record_scan) )
        {
          enclosing_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&end_record->type_header_18);
          cxx_push_class_scope(lookup_state, enclosing_class);
        }
      }
    }
  }
  if ( *scope_count == 16 )
  {
    ccm_raw_template_message(str_maximum_number_of_class_qualifie);
    *scope_count = 15;
  }
  scopes[(*scope_count)++] = class_record;
  return lookup_state;
}
