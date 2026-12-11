/* 0048d32e cxx_build_base_vtable_initializers (READ: IDA. Walks base subobjects, avoiding duplicate virtual bases, and appends needed table pointer assignments.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");
extern int __cdecl cxx_append_vtable_initializer(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate **) __asm__("FUN_0048d477");
SdsNominalRecordCandidate *__cdecl cxx_build_base_vtable_initializers(SdsNominalRecordCandidate *table_owner, SdsNominalRecordCandidate *base_cursor, SdsNodeCandidate *object_expression, SdsNodeCandidate **assignments, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0048d32e");

SdsNominalRecordCandidate *__cdecl cxx_build_base_vtable_initializers(
        SdsNominalRecordCandidate *table_owner,
        SdsNominalRecordCandidate *base_cursor,
        SdsNodeCandidate *object_expression,
        SdsNodeCandidate **assignments,
        SdsNominalRecordCandidate **visited,
        int *count)
{
  SdsNominalRecordCandidate *result;
  char *base_name;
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
      goto visit_base_subobjects;
    parent_name_length = lib_strlen(identifier_text);
    identifier_text[parent_name_length] = ':';
    identifier_text[parent_name_length + 1] = 0;
    base_name = cxx_class_name_text(class_record);
    cxx_append_identifier_component(base_name);
    if ( (base_cursor->flags_08 & 0x2000000) != 0 )
    {
      if ( !cxx_visit_base_once(class_record, visited, count) )
        goto append_table_assignment;
    }
    else
    {
      if ( (base_cursor->flags_08 & 0x4000) == 0 )
append_table_assignment:
        cxx_append_vtable_initializer(table_owner, class_record, base_cursor, object_expression, assignments);
      identifier_text[parent_name_length] = 0;
visit_base_subobjects:
      cxx_build_base_vtable_initializers(table_owner, class_record, object_expression, assignments, visited, count);
    }
  }
}
