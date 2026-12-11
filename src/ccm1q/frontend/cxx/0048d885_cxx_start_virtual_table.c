/* 0048d885 cxx_start_virtual_table (READ: IDA. Seeds base-class visitation state and starts a table entry traversal.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern int __cdecl cxx_emit_virtual_table_entries(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, int *, int) __asm__("FUN_0048d94e");
int __cdecl cxx_start_virtual_table(SdsNominalRecordCandidate *record, SdsNominalRecordCandidate *table_class, SdsNominalRecordCandidate *base, int emit_tables) __asm__("FUN_0048d885");

int __cdecl cxx_start_virtual_table(
        SdsNominalRecordCandidate *record,
        SdsNominalRecordCandidate *table_class,
        SdsNominalRecordCandidate *base,
        int emit_tables)
{
  int count;
  SdsNominalRecordCandidate *visited[64];
  SdsNominalRecordCandidate *primary_base;

  count = 0;
  if ( base )
  {
    cxx_visit_base_once(base, visited, &count);
  }
  else
  {
    primary_base = next_base_class_record(record);
    if ( primary_base )
      cxx_visit_base_once(primary_base, visited, &count);
  }
  return cxx_emit_virtual_table_entries(record, table_class, base, visited, &count, emit_tables);
}
