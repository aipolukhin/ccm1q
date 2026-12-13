/* Create a hashed symbol and install it one level inside the current scope. */
#include "compiler_abi.h"
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol_out, char *name, char symbol_class, int hash_it);
extern int scope_stack_top;
extern int __cdecl ccm_install_internal_symbol(int, int);
int *__cdecl new_scoped_symbol(int *symbol_out, char *name, char symbol_class);

int *__cdecl new_scoped_symbol(int *symbol_out, char *name, char symbol_class)
{
  ccm_create_internal_symbol(symbol_out, name, symbol_class, 1);
  *(unsigned short *)(*symbol_out + 16) = *(unsigned short *)(scope_stack_top + 2);
  ccm_install_internal_symbol(*symbol_out, *(unsigned short *)(scope_stack_top + 2) + 1);
  return symbol_out;
}
