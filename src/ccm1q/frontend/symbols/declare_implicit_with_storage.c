#include "compiler_abi.h"
extern char current_storage_class;
extern int __cdecl declare_implicit_symbol(SdsTypeHeader *, int, int);
int __cdecl declare_implicit_with_storage(SdsTypeHeader *, int, int, char);

int __cdecl declare_implicit_with_storage(SdsTypeHeader *type_header, int allow_local_redeclaration,
                            int assign_internal_name, char storage_class)
{
  char saved_storage_class = current_storage_class;
  current_storage_class = storage_class;
  int symbol = declare_implicit_symbol(type_header, allow_local_redeclaration, assign_internal_name);
  current_storage_class = saved_storage_class;
  return symbol;
}
