/* Recursively checks class bases for the virtual-table marker. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
int __cdecl cxx_base_has_virtual_table_mark(SdsSymbol *record);

int __cdecl cxx_base_has_virtual_table_mark(SdsSymbol *record)
{
  SdsSymbol *base_type;

  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    base_type = (SdsSymbol *)ccm_function_descriptor(&record->type_header);
    if ( (base_type->flags & 0x20) != 0 || cxx_base_has_virtual_table_mark(base_type) )
      return 1;
  }
  return 0;
}
