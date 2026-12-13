/* Resolves successive class qualifiers in the saved identifier, leaving the full spelling intact on exit. A space ends qualifier splitting. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *, const char *);
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *, char);
extern int __cdecl ccm_find_internal_symbol(char);
extern char __cdecl ccm_template_diagnostic(char *, int);
extern char str_bldmcql[];
extern char identifier_text[256];
char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *scope);

char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *scope)
{
  char qualified_name[256];
  lib_strcpy(qualified_name, identifier_text);
  const char *input = qualified_name;
  int after_space = 0;
  SdsSymbol *qualifier = 0;
  for ( scope->depth = 0; ; ++scope->depth )
  {
    char *component = identifier_text;
    while ( *input && (after_space || input[0] != ':' || input[1] != ':') )
    {
      if ( *input == ' ' )
        after_space = 1;
      *component++ = *input++;
    }
    if ( !*input )
      break;

    input += 2;
    *component = 0;
    qualifier = scope->depth ? cxx_find_nested_tag(qualifier, 1)
                             : (SdsSymbol *)ccm_find_internal_symbol(1);
    if ( !qualifier )
      ccm_template_diagnostic(str_bldmcql, (int)qualified_name);
    scope->scopes[scope->depth] = qualifier;
  }
  return lib_strcpy(identifier_text, qualified_name);
}
