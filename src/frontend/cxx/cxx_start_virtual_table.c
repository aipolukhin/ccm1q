/* Seeds base-class visitation state and starts a table entry traversal. */
#include "compiler_abi.h"
extern int cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
extern SdsSymbol *next_base_class_record(SdsSymbol *record);
extern int cxx_emit_virtual_table_entries(SdsSymbol *, SdsSymbol *, SdsSymbol *, SdsSymbol **, int *, int);
int cxx_start_virtual_table(SdsSymbol *record, SdsSymbol *table_class, SdsSymbol *base, int emit_tables);

int cxx_start_virtual_table(
        SdsSymbol *record,
        SdsSymbol *table_class,
        SdsSymbol *base,
        int emit_tables)
{
  int count;
  SdsSymbol *visited[64];
  SdsSymbol *primary_base;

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
