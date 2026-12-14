/* Traverses nonvirtual base paths and records the virtual base types encountered. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "cxx_parse_state.h"

SdsSymbol *next_base_class_record(SdsSymbol *record);
void cxx_collect_virtual_base_types(SdsSymbol *record, SdsSymbol **visited, int *count);

void cxx_collect_virtual_base_types(
        SdsSymbol *record,
        SdsSymbol **visited,
        int *count)
{
  SdsSymbol *result;
  SdsSymbol *base;

  while ( 1 )
  {
    result = next_base_class_record(record);
    record = result;
    if ( !result )
      break;
    base = type_derivation_symbol(&result->type_header);
    if ( (record->flags & 0x2000000) != 0 )
      cxx_visit_base_once(base, visited, count);
    else
      cxx_collect_virtual_base_types(base, visited, count);
  }
}
