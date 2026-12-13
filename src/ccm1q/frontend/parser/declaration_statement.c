#include "compiler_abi.h"
#include "options_file.h"
extern unsigned int __cdecl external_declarations(int, char, unsigned int, int);
extern char current_storage_class;
int __cdecl declaration_statement(int scope_kind, int initializer_flags);

int __cdecl declaration_statement(int scope_kind, int initializer_flags)
{
  if ( scope_kind == 1 )
    return external_declarations(1, compiler_options.dialect != 0, 0, initializer_flags);
  else
    return external_declarations(scope_kind, current_storage_class, 0, initializer_flags);
}
