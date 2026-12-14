#include "compiler_abi.h"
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
int find_typedef_symbol(int);
int find_declared_symbol(int type_token, int storage_class)
{
  int tag_address;
  int nested_tag_address;

  if ( !compiler_options.dialect )
    return (int)ccm_find_internal_symbol(1);
  tag_address = 0;
  if ( scope_stack_top->lookup_floor )
    tag_address = (int)ccm_find_internal_symbol(5);
  if ( !tag_address
    && cxx_class_depth.depth
    && !lib_strncmp(cxx_class_depth.scopes[cxx_class_depth.depth - 1]->name, &identifier_text, symbol_length_limit) )
  {
    tag_address = (int)cxx_class_depth.scopes[cxx_class_depth.depth - 1];
  }
  if ( !tag_address )
  {
    if ( cxx_current_class )
    {
      nested_tag_address = (int)cxx_find_nested_tag(cxx_current_class, 1);
      if ( nested_tag_address )
        return nested_tag_address;
    }
    if ( type_token == 32 && (nominal_record_unflagged() && storage_class != 115 || !nominal_record_unflagged() && scope_stack_top->lookup_floor) )
      return 0;
    tag_address = (int)ccm_find_internal_symbol(1);
  }
  if ( !tag_address )
    return find_typedef_symbol(0);
  return tag_address;
}
