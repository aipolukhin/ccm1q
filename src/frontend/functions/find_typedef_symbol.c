#include "compiler_abi.h"
#include "declarator_types.h"
#include "symbol_lookup.h"
#include "symbol_kinds.h"
#include "options_file.h"
#include "cxx_parse_state.h"

SdsSymbol *cxx_find_type_name(SdsClassLookupState *, int, int *);
extern SdsClassLookupState cxx_access_scope_names;
extern int cxx_access_scope_kind;
SdsSymbol *find_typedef_symbol(int scope_prefixed)
{
  SdsSymbol *symbol;

  if ( compiler_options.dialect )
    return cxx_find_type_name(&cxx_access_scope_names, scope_prefixed, &cxx_access_scope_kind);
  symbol = ccm_find_internal_symbol(0);
  if (symbol && symbol->record_class == SDS_SYMBOL_TYPEDEF)
    return symbol;
  return 0;
}
