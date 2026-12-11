/* 0048ceee cxx_finalize_virtual_tables (READ: IDA. Checks whether tables need emission and starts the primary table and a separate traversal of base subobjects.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_start_virtual_table(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int) __asm__("FUN_0048d885");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNominalRecordCandidate *__cdecl cxx_emit_base_virtual_tables(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, int *, int) __asm__("FUN_0048d734");
extern int __cdecl cxx_needs_virtual_tables(SdsNominalRecordCandidate *, int *) __asm__("FUN_0048d08b");
void __cdecl cxx_finalize_virtual_tables(SdsNominalRecordCandidate *class_record, int emit_tables) __asm__("FUN_0048ceee");

void __cdecl cxx_finalize_virtual_tables(SdsNominalRecordCandidate *class_record, int emit_tables)
{
  int needs_primary_table;
  if ( !(class_record->flags_08 & 0x10) )
    return;
  if ( emit_tables && !cxx_needs_virtual_tables(class_record, &needs_primary_table) )
    return;
  if ( emit_tables )
    lib_strcpy(&identifier_text, cxx_class_name_text(class_record));
  if ( !emit_tables || needs_primary_table )
    cxx_start_virtual_table(class_record, class_record, nullptr, emit_tables);

  /* The original LEA takes the address of a 256-byte stack work area. */
  SdsNominalRecordCandidate *visited[64];
  int visited_count = 0;
  cxx_emit_base_virtual_tables(class_record, class_record, visited, &visited_count, emit_tables);
}
