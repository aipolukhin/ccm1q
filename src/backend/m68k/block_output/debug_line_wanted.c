#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"

int debug_line_wanted(const SdsSymbol *line_symbol)
{
  if ( !compiler_options.emit_debug_info )
    return 0;
  if ( !compiler_options.limit_debug_info )
    return 1;
  if ( !line_symbol )
    return 0;

  int symbol_class = line_symbol->record_class;
  return (symbol_class < SDS_SYMBOL_FIRST_STATEMENT_RECORD || symbol_class > SDS_SYMBOL_LAST_STATEMENT_RECORD)
    && symbol_class != 80 && symbol_class != SDS_SYMBOL_SWITCH_CASE;
}
