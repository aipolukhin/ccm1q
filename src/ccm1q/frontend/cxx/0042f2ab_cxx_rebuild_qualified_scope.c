/* 0042f2ab cxx_rebuild_qualified_scope (READ: IDA. Resolves successive class qualifiers in the saved identifier, leaving the full spelling intact on exit. A space ends qualifier splitting.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *, char) __asm__("FUN_004308cc");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern char __cdecl ccm_template_diagnostic(char *, int) __asm__("FUN_00492fa0");
extern char str_bldmcql[] __asm__("s_bldmcql:_%s_004a5a00");
extern char identifier_text[256] __asm__("DAT_004be4e0");
char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *scope) __asm__("FUN_0042f2ab");

char *__cdecl cxx_rebuild_qualified_scope(SdsClassLookupState *scope)
{
  char qualified_name[256];
  lib_strcpy(qualified_name, identifier_text);
  const char *input = qualified_name;
  int after_space = 0;
  SdsNominalRecordCandidate *qualifier = nullptr;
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
                             : (SdsNominalRecordCandidate *)ccm_find_internal_symbol(1);
    if ( !qualifier )
      ccm_template_diagnostic(str_bldmcql, (int)qualified_name);
    scope->scopes[scope->depth] = qualifier;
  }
  return lib_strcpy(identifier_text, qualified_name);
}
