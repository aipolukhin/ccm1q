/* Builds virtual table pointer assignment expressions for the primary class and its base subobjects. */
#include "compiler_abi.h"
extern int cxx_needs_virtual_tables(SdsSymbol *record, int *needs_primary_table);
extern char *cxx_class_name_text(SdsSymbol *class_record);
extern char *lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern int cxx_append_vtable_initializer(SdsSymbol *, SdsSymbol *, SdsSymbol *, SdsExpression *, SdsExpression **);
extern SdsSymbol *cxx_build_base_vtable_initializers(SdsSymbol *, SdsSymbol *, SdsExpression *, SdsExpression **, SdsSymbol **, int *);
SdsExpression *cxx_build_vtable_initializers(SdsSymbol *class_record, SdsExpression *object)
{
  int needs_primary_table;
  if ( (class_record->flags & 0x10) == 0 ||
       !cxx_needs_virtual_tables(class_record, &needs_primary_table) )
    return 0;
  lib_strcpy(&identifier_text, cxx_class_name_text(class_record));
  SdsExpression *assignments = 0;
  if ( needs_primary_table )
    cxx_append_vtable_initializer(class_record, class_record, 0, object, &assignments);

  /* The base visitation helper receives 256 bytes of scratch storage. */
  SdsSymbol *visited[64];
  int visited_count = 0;
  cxx_build_base_vtable_initializers(class_record, class_record, object, &assignments, visited, &visited_count);
  return assignments;
}
