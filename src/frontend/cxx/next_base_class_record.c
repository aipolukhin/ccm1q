#include "compiler_abi.h"
#include "symbol_kinds.h"

SdsSymbol *next_base_class_record(SdsSymbol *record)
{
  struct SdsSymbol *next_record;

  next_record = record->next;
  if ( next_record && next_record->record_class == SDS_SYMBOL_BASE_CLASS )
    return next_record;
  else
    return 0;
}
