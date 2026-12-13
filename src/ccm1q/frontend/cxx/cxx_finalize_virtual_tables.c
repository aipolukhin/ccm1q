/* Checks whether tables need emission and starts the primary table and a separate traversal of base subobjects. */
#include "compiler_abi.h"
extern int __cdecl cxx_start_virtual_table(SdsSymbol *, SdsSymbol *, SdsSymbol *, int);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern SdsSymbol *__cdecl cxx_emit_base_virtual_tables(SdsSymbol *, SdsSymbol *, SdsSymbol **, int *, int);
extern int __cdecl cxx_needs_virtual_tables(SdsSymbol *, int *);
void __cdecl cxx_finalize_virtual_tables(SdsSymbol *class_record, int emit_tables);

void __cdecl cxx_finalize_virtual_tables(SdsSymbol *class_record, int emit_tables)
{
  int needs_primary_table;
  if ( !(class_record->flags & 0x10) )
    return;
  if ( emit_tables && !cxx_needs_virtual_tables(class_record, &needs_primary_table) )
    return;
  if ( emit_tables )
    lib_strcpy(&identifier_text, cxx_class_name_text(class_record));
  if ( !emit_tables || needs_primary_table )
    cxx_start_virtual_table(class_record, class_record, 0, emit_tables);

  /* The original LEA takes the address of a 256-byte stack work area. */
  SdsSymbol *visited[64];
  int visited_count = 0;
  cxx_emit_base_virtual_tables(class_record, class_record, visited, &visited_count, emit_tables);
}
