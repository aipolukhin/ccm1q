/* Consumes the complement token and class identifier and verifies that the destructor name matches the innermost qualifier. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
extern char *copy_token_name();
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_destructor_name_mismatch[];
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char identifier_text;
extern int unget_token();
extern char str_invalid_use_of_complement_operat[];
extern int next_token();
extern char str_not_followed_by_identifier[];
int __cdecl cxx_parse_qualified_destructor_name(int *token_out, SdsClassLookupState *lookup_state);

int __cdecl cxx_parse_qualified_destructor_name(int *token_out, SdsClassLookupState *lookup_state)
{
  if ( *token_out == 41 )
  {
    if ( lookup_state->depth )
    {
      if ( next_token() == TOKEN_IDENTIFIER )
      {
        copy_token_name();
        if ( !lib_strcmp(&identifier_text, lookup_state->scopes[lookup_state->depth - 1]->name) )
        {
          *token_out = 57;
          return 1;
        }
        else
        {
          ccm_raw_template_message(str_destructor_name_mismatch);
          return 0;
        }
      }
      else
      {
        unget_token();
        ccm_raw_template_message(str_invalid_use_of_complement_operat);
        return 0;
      }
    }
    else
    {
      ccm_raw_template_message(str_invalid_use_of_complement_operat);
      return 0;
    }
  }
  else
  {
    unget_token();
    ccm_raw_template_message(str_not_followed_by_identifier);
    return 0;
  }
}
