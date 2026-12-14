#include "compiler_abi.h"
#include "declarator_types.h"
#include "scanner_tokens.h"
#include "symbol_lookup.h"
#include "cxx_parse_state.h"
#include "frontend_scope.h"
#include "options_file.h"

extern SdsScopeEntry *scope_stack_top;
extern SdsClassLookupState cxx_class_depth;
int lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern char identifier_text;
extern unsigned short symbol_length_limit;
SdsSymbol *cxx_find_nested_tag(SdsSymbol *cursor, char);
extern SdsSymbol *cxx_current_class;
int nominal_record_unflagged(void);
SdsSymbol *find_declared_symbol(int following_token, int storage_class)
{
  SdsSymbol *tag;
  SdsSymbol *nested_tag;

  if ( !compiler_options.dialect )
    return ccm_find_internal_symbol(1);
  tag = 0;
  if ( scope_stack_top->lookup_floor )
    tag = ccm_find_internal_symbol(5);
  if ( !tag
    && cxx_class_depth.depth
    && !lib_strncmp(cxx_class_depth.scopes[cxx_class_depth.depth - 1]->name, &identifier_text, symbol_length_limit) )
  {
    tag = cxx_class_depth.scopes[cxx_class_depth.depth - 1];
  }
  if ( !tag )
  {
    if ( cxx_current_class )
    {
      nested_tag = cxx_find_nested_tag(cxx_current_class, 1);
      if ( nested_tag )
        return nested_tag;
    }
    if ( following_token == TOKEN_SEMICOLON && (nominal_record_unflagged() && storage_class != TOKEN_KEYWORD_FRIEND || !nominal_record_unflagged() && scope_stack_top->lookup_floor) )
      return 0;
    tag = ccm_find_internal_symbol(1);
  }
  if ( !tag )
    return find_typedef_symbol(0);
  return tag;
}
