/* 00434d80 declare_implicit_with_storage (READ: IDA saves current_storage_class, installs the fourth argument for declare_implicit_symbol and restores it before returning the symbol.) */
#include "ccm1q_raw.h"
extern char current_storage_class __asm__("DAT_004bdc14");
extern int __cdecl declare_implicit_symbol(SdsTypeHeaderCandidate *, int, int) __asm__("FUN_00434dc5");
int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *, int, int, char) __asm__("FUN_00434d80");

int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration,
                            int assign_internal_name, char storage_class)
{
  char saved_storage_class = current_storage_class;
  current_storage_class = storage_class;
  int symbol = declare_implicit_symbol(type_header, allow_local_redeclaration, assign_internal_name);
  current_storage_class = saved_storage_class;
  return symbol;
}
