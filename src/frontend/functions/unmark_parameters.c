#include "compiler_abi.h"
#include "type_queries.h"

SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
unsigned int unmark_parameters(SdsTypeHeader *type_header)
{
  unsigned int result;
  SdsSymbol *parameter_record;
  SdsSymbol *cursor;

  result = type_derivation_word(type_header);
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
