/* 0043ab51 cxx_parse_qualified_destructor_name (READ: IDA. Consumes the complement token and class identifier and verifies that the destructor name matches the innermost qualifier.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_destructor_name_mismatch[] __asm__("s_destructor_name_mismatch_004a6508");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char identifier_text __asm__("DAT_004be4e0");
extern int unget_token() __asm__("FUN_0041a869");
extern char str_invalid_use_of_complement_operat[] __asm__("s_invalid_use_of_complement_operat_004a64e0");
extern int next_token() __asm__("FUN_0041a750");
extern char str_not_followed_by_identifier[] __asm__("s_::_not_followed_by_identifier_004a5288");
int __cdecl cxx_parse_qualified_destructor_name(int *token_out, SdsClassLookupState *lookup_state) __asm__("FUN_0043ab51");

int __cdecl cxx_parse_qualified_destructor_name(int *token_out, SdsClassLookupState *lookup_state)
{
  if ( *token_out == 41 )
  {
    if ( lookup_state->depth )
    {
      if ( next_token() == 57 )
      {
        copy_token_name();
        if ( !lib_strcmp(&identifier_text, lookup_state->scopes[lookup_state->depth - 1]->name_prefix_30) )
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
