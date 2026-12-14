/* Create a hashed symbol and install it one level inside the current scope. */
#include "compiler_abi.h"
#include "frontend_scope.h"

unsigned int *ccm_create_internal_symbol(unsigned int *symbol_out, char *name, char symbol_class, int hash_it);
extern SdsScopeEntry *scope_stack_top;
int ccm_install_internal_symbol(int, int);
int *new_scoped_symbol(int *symbol_out, char *name, char symbol_class)
{
  unsigned int address;
  ccm_create_internal_symbol(&address, name, symbol_class, 1);
  *symbol_out = (int)address;
  SdsSymbol *symbol = (SdsSymbol *)address;
  symbol->lookup_scope = scope_stack_top->lookup_floor;
  ccm_install_internal_symbol(*symbol_out, scope_stack_top->lookup_floor + 1);
  return symbol_out;
}
