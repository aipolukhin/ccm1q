/* 0048cfb8 cxx_build_vtable_initializers (READ: IDA. Builds virtual table pointer assignment expressions for the primary class and its base subobjects.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_needs_virtual_tables(SdsNominalRecordCandidate *record, int *needs_primary_table) __asm__("FUN_0048d08b");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl cxx_append_vtable_initializer(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate **) __asm__("FUN_0048d477");
extern SdsNominalRecordCandidate *__cdecl cxx_build_base_vtable_initializers(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate **, SdsNominalRecordCandidate **, int *) __asm__("FUN_0048d32e");
SdsNodeCandidate *__cdecl cxx_build_vtable_initializers(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object) __asm__("FUN_0048cfb8");

SdsNodeCandidate *__cdecl cxx_build_vtable_initializers(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object)
{
  int needs_primary_table;
  if ( (class_record->flags_08 & 0x10) == 0 ||
       !cxx_needs_virtual_tables(class_record, &needs_primary_table) )
    return nullptr;
  lib_strcpy(&identifier_text, cxx_class_name_text(class_record));
  SdsNodeCandidate *assignments = nullptr;
  if ( needs_primary_table )
    cxx_append_vtable_initializer(class_record, class_record, nullptr, object, &assignments);

  /* IDA shows a 256-byte stack area passed to the base visitation helper. */
  SdsNominalRecordCandidate *visited[64];
  int visited_count = 0;
  cxx_build_base_vtable_initializers(class_record, class_record, object, &assignments, visited, &visited_count);
  return assignments;
}
