#include "compiler_abi.h"
#include "symbol_kinds.h"

unsigned int *ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
int record_switch_case_value(int symbol_word)
{
  SdsSymbol *symbol;

  ccm_create_internal_symbol((unsigned int *)&symbol, 0, SDS_SYMBOL_SWITCH_CASE, 0);
  symbol->payload = symbol_word;
  return symbol_word;
}
