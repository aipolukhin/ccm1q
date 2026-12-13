/* Finds the offset stored for a virtual base in the class base-member sequence. */
#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
int __cdecl cxx_virtual_base_offset(SdsSymbol *record, SdsSymbol *base_record);

int __cdecl cxx_virtual_base_offset(SdsSymbol *record, SdsSymbol *base_record)
{
  SdsSymbol *nested_base_type;
  int nested_offset;
  unsigned int requested_base_type;

  requested_base_type = ccm_function_descriptor(&base_record->type_header);
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    if ( (record->flags & 0x2000000) != 0 )
    {
      if ( ccm_function_descriptor(&record->type_header) == requested_base_type )
        return record->payload;
    }
    else
    {
      nested_base_type = (SdsSymbol *)ccm_function_descriptor(&record->type_header);
      nested_offset = cxx_virtual_base_offset(nested_base_type, base_record);
      if ( nested_offset != -1 )
        return nested_offset + record->payload;
    }
  }
  return -1;
}
