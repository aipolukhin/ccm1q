/* 0048d734 cxx_emit_base_virtual_tables (READ: IDA. Traverses base subobjects and emits their needed virtual tables while restoring the qualified table name.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern int __cdecl cxx_start_virtual_table(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int) __asm__("FUN_0048d885");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");
SdsNominalRecordCandidate *__cdecl cxx_emit_base_virtual_tables(SdsNominalRecordCandidate *table_owner, SdsNominalRecordCandidate *base_cursor, SdsNominalRecordCandidate **visited, int *count, int emit_tables) __asm__("FUN_0048d734");

SdsNominalRecordCandidate *__cdecl cxx_emit_base_virtual_tables(
        SdsNominalRecordCandidate *table_owner,
        SdsNominalRecordCandidate *base_cursor,
        SdsNominalRecordCandidate **visited,
        int *count,
        int emit_tables)
{
  SdsNominalRecordCandidate *result;
  char *qualified_class_name;
  size_t parent_name_length;
  SdsNominalRecordCandidate *class_record;

  while ( 1 )
  {
    result = next_base_class_record(base_cursor);
    base_cursor = result;
    if ( !result )
      return result;
    class_record = (SdsNominalRecordCandidate *)ccm_function_descriptor(&result->type_header_18);
    if ( (class_record->flags_08 & 0x10) == 0 )
      goto visit_nested_bases;
    if ( emit_tables )
    {
      parent_name_length = lib_strlen(identifier_text);
      identifier_text[parent_name_length] = ':';
      identifier_text[parent_name_length + 1] = 0;
      qualified_class_name = cxx_class_name_text(class_record);
      cxx_append_identifier_component(qualified_class_name);
    }
    if ( (base_cursor->flags_08 & 0x2000000) == 0 )
    {
      if ( (base_cursor->flags_08 & 0x4000) != 0 )
        goto restore_table_name;
      goto emit_base_table;
    }
    if ( !cxx_visit_base_once(class_record, visited, count) )
    {
emit_base_table:
      cxx_start_virtual_table(table_owner, class_record, base_cursor, emit_tables);
restore_table_name:
      if ( emit_tables )
        identifier_text[parent_name_length] = 0;
visit_nested_bases:
      cxx_emit_base_virtual_tables(table_owner, class_record, visited, count, emit_tables);
    }
  }
}
