/* Recursively checks class bases for the virtual-table marker. */
#include "compiler_abi.h"
#include "type_queries.h"

SdsSymbol *next_base_class_record(SdsSymbol *record);
int cxx_base_has_virtual_table_mark(SdsSymbol *record)
{
  SdsSymbol *base_type;

  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    base_type = type_derivation_symbol(&record->type_header);
    if ( (base_type->flags & 0x20) != 0 || cxx_base_has_virtual_table_mark(base_type) )
      return 1;
  }
  return 0;
}
