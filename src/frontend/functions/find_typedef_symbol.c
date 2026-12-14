#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "options_file.h"
#include "cxx_parse_state.h"

SdsSymbol *cxx_find_type_name(SdsClassLookupState *, int, int *);
extern SdsClassLookupState cxx_access_scope_names;
extern int cxx_access_scope_kind;
int ccm_find_internal_symbol(char);
int find_typedef_symbol(int scope_prefixed)
{
  int typedef_address;

  if ( compiler_options.dialect )
    return (int)cxx_find_type_name(&cxx_access_scope_names, scope_prefixed, &cxx_access_scope_kind);
  typedef_address = ccm_find_internal_symbol(0);
  if ( typedef_address )
  {
    if ( ((const SdsSymbol *)typedef_address)->record_class != SDS_SYMBOL_TYPEDEF )
      return 0;
  }
  return typedef_address;
}
