/* 0042f21e cxx_prefix_scope_to_identifier (READ: IDA. Prepends class scope names and separators to the current identifier text.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char __cdecl cxx_append_identifier_component(char *) __asm__("FUN_0042eef0");
extern char str_qualified_friend_separator[] __asm__("DAT_004a59fc");
char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope) __asm__("FUN_0042f21e");

char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope)
{
  char original_name[256];
  lib_strcpy(original_name, &identifier_text);
  identifier_text = 0;
  for ( int index = 0; index < scope->depth; ++index )
  {
    cxx_append_identifier_component(scope->scopes[index]->name_prefix_30);
    cxx_append_identifier_component(str_qualified_friend_separator);
  }
  return cxx_append_identifier_component(original_name);
}
