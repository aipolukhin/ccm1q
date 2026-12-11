/* 004358e3 declaration_statement (READ: external_declarations for a declaration inside a block (storage class by kind: 1 the dialect's, else the current)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl external_declarations(int, char, _DWORD, int) __asm__("FUN_0043594d");
extern char opt_50_dialect __asm__("DAT_004be690");
extern char current_storage_class __asm__("DAT_004bdc14");
int __cdecl declaration_statement(int scope_kind, int initializer_flags) __asm__("FUN_004358e3");

int __cdecl declaration_statement(int scope_kind, int initializer_flags)
{
  if ( scope_kind == 1 )
    return external_declarations(1, opt_50_dialect != 0, 0, initializer_flags);
  else
    return external_declarations(scope_kind, current_storage_class, 0, initializer_flags);
}
