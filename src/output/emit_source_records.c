#include "compiler_abi.h"
#include "object_type_encoding.h"
#include "symbol_lookup.h"
#include "symbol_kinds.h"

int emit_source_records(void)
{
  int result;
  SdsSymbol *source_symbol;
  SdsSymbol *directory_symbol;

  emit_object_record(internal_symbol_head, 0);
  source_symbol = internal_symbol_head;
  source_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
  result = (int)source_symbol->next;
  directory_symbol = source_symbol->next;
  if ( directory_symbol )
  {
    result = directory_symbol->record_class;
    if ( result == SDS_SYMBOL_SOURCE_DIRECTORY )
    {
      result = (int)source_symbol->next;
      if ( (directory_symbol->flags & SDS_SYMBOL_SUPPRESS_OUTPUT) == 0 )
      {
        emit_object_record(directory_symbol, 0);
        directory_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
        return (int)directory_symbol;
      }
    }
  }
  return result;
}
