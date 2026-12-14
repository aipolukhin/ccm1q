/* Create a hashed symbol and install it one level inside the current scope. */
#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "frontend_scope.h"

extern SdsScopeEntry *scope_stack_top;
SdsSymbol *new_scoped_symbol(const char *name, char symbol_class)
{
  SdsSymbol *symbol = ccm_create_internal_symbol(name, symbol_class, 1);
  symbol->lookup_scope = scope_stack_top->lookup_floor;
  ccm_install_internal_symbol(symbol, scope_stack_top->lookup_floor + 1);
  return symbol;
}
