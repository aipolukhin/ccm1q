/* Traverses nonvirtual base paths and records the virtual base types encountered. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
void __cdecl cxx_collect_virtual_base_types(SdsSymbol *record, SdsSymbol **visited, int *count);

void __cdecl cxx_collect_virtual_base_types(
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
    base = (SdsSymbol *)ccm_function_descriptor(&result->type_header);
    if ( (record->flags & 0x2000000) != 0 )
      cxx_visit_base_once(base, visited, count);
    else
      cxx_collect_virtual_base_types(base, visited, count);
  }
}
