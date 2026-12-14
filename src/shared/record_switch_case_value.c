#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "symbol_kinds.h"

int record_switch_case_value(int symbol_word)
{
  SdsSymbol *symbol;

  symbol = ccm_create_internal_symbol(0, SDS_SYMBOL_SWITCH_CASE, 0);
  symbol->payload = symbol_word;
  return symbol_word;
}
