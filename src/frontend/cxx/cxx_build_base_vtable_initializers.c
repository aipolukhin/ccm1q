/* Walks base subobjects, avoiding duplicate virtual bases, and appends needed table pointer assignments. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern size_t __cdecl lib_strlen(const char *Str);
extern char identifier_text[256];
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
extern int __cdecl cxx_append_vtable_initializer(SdsSymbol *, SdsSymbol *, SdsSymbol *, SdsExpression *, SdsExpression **);
SdsSymbol *__cdecl cxx_build_base_vtable_initializers(SdsSymbol *table_owner, SdsSymbol *base_cursor, SdsExpression *object_expression, SdsExpression **assignments, SdsSymbol **visited, int *count);

SdsSymbol *__cdecl cxx_build_base_vtable_initializers(
        SdsSymbol *table_owner,
        SdsSymbol *base_cursor,
        SdsExpression *object_expression,
        SdsExpression **assignments,
        SdsSymbol **visited,
        int *count)
{
  SdsSymbol *result;
  char *base_name;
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
      goto visit_base_subobjects;
    parent_name_length = lib_strlen(identifier_text);
    identifier_text[parent_name_length] = ':';
    identifier_text[parent_name_length + 1] = 0;
    base_name = cxx_class_name_text(class_record);
    cxx_append_identifier_component(base_name);
    if ( (base_cursor->flags & 0x2000000) != 0 )
    {
      if ( !cxx_visit_base_once(class_record, visited, count) )
        goto append_table_assignment;
    }
    else
    {
      if ( (base_cursor->flags & 0x4000) == 0 )
append_table_assignment:
        cxx_append_vtable_initializer(table_owner, class_record, base_cursor, object_expression, assignments);
      identifier_text[parent_name_length] = 0;
visit_base_subobjects:
      cxx_build_base_vtable_initializers(table_owner, class_record, object_expression, assignments, visited, count);
    }
  }
}
