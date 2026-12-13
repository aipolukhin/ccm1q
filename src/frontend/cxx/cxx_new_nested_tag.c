/* Creates the tag record, attaches the scope number selected by the enclosing class depth, and registers the tag in that scope. */
#include "compiler_abi.h"
#include "frontend_scope.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"

extern SdsScopeEntry *scope_stack_top;
extern SdsClassLookupState cxx_class_depth;
int nominal_record_unflagged(void);
unsigned int *ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern char identifier_text;
int ccm_install_internal_symbol(int, int);
SdsSymbol *cxx_new_nested_tag(char record_class)
{
  const SdsScopeEntry *scope = scope_stack_top;
  if ( nominal_record_unflagged() && cxx_class_depth.depth )
    scope += cxx_class_depth.depth;

  SdsSymbol *symbol;
  ccm_create_internal_symbol((unsigned int *)&symbol, &identifier_text, record_class, 1);
  const unsigned short tag_scope_id = scope->lookup_floor;
  cxx_set_symbol_scope_id(symbol, tag_scope_id);
  ccm_install_internal_symbol((int)symbol, scope->lookup_floor + 1);
  return symbol;
}
