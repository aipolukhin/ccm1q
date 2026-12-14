#include "compiler_abi.h"
#include "options_file.h"

#include "declarator_types.h"
extern char current_storage_class;
int declaration_statement(int scope_kind, int initializer_flags)
{
  if ( scope_kind == 1 )
    return external_declarations(DECLARATION_FILE_SCOPE, compiler_options.dialect != 0, 0, initializer_flags);
  else
    return external_declarations(scope_kind, current_storage_class, 0, initializer_flags);
}
