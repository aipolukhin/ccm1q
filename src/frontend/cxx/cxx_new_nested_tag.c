/* Creates the tag record, attaches the scope number selected by the enclosing class depth, and registers the tag in that scope. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern const unsigned short *scope_stack_top;
extern SdsClassLookupState cxx_class_depth;
extern int nominal_record_unflagged(void);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern char identifier_text;
extern int __cdecl ccm_install_internal_symbol(int, int);
SdsSymbol *__cdecl cxx_new_nested_tag(char record_class);

SdsSymbol *__cdecl cxx_new_nested_tag(char record_class)
{
  const unsigned short *scope = scope_stack_top;
  if ( nominal_record_unflagged() && cxx_class_depth.depth )
    scope += 2 * cxx_class_depth.depth;

  SdsSymbol *symbol;
  ccm_create_internal_symbol((unsigned int *)&symbol, &identifier_text, record_class, 1);
  const unsigned short tag_scope_id = scope[1];
  cxx_set_symbol_scope_id(symbol, tag_scope_id);
  ccm_install_internal_symbol((int)symbol, scope[1] + 1);
  return symbol;
}
