/* Traverses base subobjects and emits their needed virtual tables while restoring the qualified table name. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern size_t __cdecl lib_strlen(const char *Str);
extern char identifier_text[256];
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern int __cdecl cxx_start_virtual_table(SdsSymbol *, SdsSymbol *, SdsSymbol *, int);
extern int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
SdsSymbol *__cdecl cxx_emit_base_virtual_tables(SdsSymbol *table_owner, SdsSymbol *base_cursor, SdsSymbol **visited, int *count, int emit_tables);

SdsSymbol *__cdecl cxx_emit_base_virtual_tables(
        SdsSymbol *table_owner,
        SdsSymbol *base_cursor,
        SdsSymbol **visited,
        int *count,
        int emit_tables)
{
  SdsSymbol *result;
  char *qualified_class_name;
  size_t parent_name_length;
  SdsSymbol *class_record;

  while ( 1 )
  {
    result = next_base_class_record(base_cursor);
    base_cursor = result;
    if ( !result )
      return result;
    class_record = (SdsSymbol *)ccm_function_descriptor(&result->type_header);
    if ( (class_record->flags & 0x10) == 0 )
      goto visit_nested_bases;
    if ( emit_tables )
    {
      parent_name_length = lib_strlen(identifier_text);
      identifier_text[parent_name_length] = ':';
      identifier_text[parent_name_length + 1] = 0;
      qualified_class_name = cxx_class_name_text(class_record);
      cxx_append_identifier_component(qualified_class_name);
    }
    if ( (base_cursor->flags & 0x2000000) == 0 )
    {
      if ( (base_cursor->flags & 0x4000) != 0 )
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
