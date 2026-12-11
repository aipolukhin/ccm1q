/* 00429400. Create a hashed symbol and install it one level inside the current scope. */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *symbol_out, char *name, char symbol_class, int hash_it) __asm__("FUN_004291f5");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
int *__cdecl new_scoped_symbol(int *symbol_out, char *name, char symbol_class) __asm__("FUN_00429400");

int *__cdecl new_scoped_symbol(int *symbol_out, char *name, char symbol_class)
{
  ccm_create_internal_symbol(symbol_out, name, symbol_class, 1);
  *(_WORD *)(*symbol_out + 16) = *(_WORD *)(scope_stack_top + 2);
  ccm_install_internal_symbol(*symbol_out, *(unsigned __int16 *)(scope_stack_top + 2) + 1);
  return symbol_out;
}
