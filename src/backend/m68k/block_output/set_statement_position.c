#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"

int set_diagnostic_position(int);
extern SdsSymbol *last_statement_symbol;
int set_statement_position(SdsSymbol *symbol)
{
  if ( symbol->record_class < SDS_SYMBOL_FIRST_STATEMENT_RECORD || symbol->record_class > SDS_SYMBOL_LAST_STATEMENT_RECORD )
    return set_diagnostic_position(0);
  if ( compiler_options.emit_debug_info )
  {
    if ( !compiler_options.limit_debug_info )
      last_statement_symbol = symbol;
  }
  return set_diagnostic_position(symbol->saved_token_position);
}
