#include "compiler_abi.h"
#include "object_type_encoding.h"
#include "symbol_lookup.h"
#include "symbol_kinds.h"

void emit_source_records(void)
{
  SdsSymbol *source_symbol;
  SdsSymbol *directory_symbol;

  emit_object_record(internal_symbol_head, 0);
  source_symbol = internal_symbol_head;
  source_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
  directory_symbol = source_symbol->next;
  if (directory_symbol && directory_symbol->record_class == SDS_SYMBOL_SOURCE_DIRECTORY &&
      !(directory_symbol->flags & SDS_SYMBOL_SUPPRESS_OUTPUT)) {
    emit_object_record(directory_symbol, 0);
    directory_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
  }
}
