#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
unsigned int __cdecl unmark_parameters(SdsTypeHeader *type_header);

unsigned int __cdecl unmark_parameters(SdsTypeHeader *type_header)
{
  unsigned int result;
  SdsSymbol *parameter_record;
  SdsSymbol *cursor;

  result = ccm_function_descriptor(type_header);
  for ( cursor = (SdsSymbol *)result; cursor; result = (unsigned int)next_parameter_record(&cursor, &cursor) )
  {
    parameter_record = cursor;
    cursor->flags &= ~8u;
    result = parameter_record->record_class;
    if ( result == 115 )
      break;
  }
  return result;
}
