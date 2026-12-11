/* 00475c21 cxx_member_access_specifier (READ: IDA. Consumes consecutive access specifiers, applies the public, protected or private flag, and diagnoses a missing colon.) */
#include "ccm1q_raw.h"
extern int peek_token() __asm__("FUN_0041a8b7");
extern int next_token() __asm__("FUN_0041a750");
extern int unget_token() __asm__("FUN_0041a869");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_missing_colon_after_access_spec[] __asm__("s_missing_colon_after_access_spec_004ae148");
int __cdecl cxx_member_access_specifier(int *current_access) __asm__("FUN_00475c21");

int __cdecl cxx_member_access_specifier(int *current_access)
{
  int next_token_code;
  int access_token;

  while ( 1 )
  {
    next_token_code = peek_token();
    access_token = next_token_code;
    if ( next_token_code != 121 && next_token_code != 120 && next_token_code != 119 )
      break;
    next_token();
    if ( access_token == 121 )
    {
      *current_access = 0;
    }
    else if ( access_token == 120 )
    {
      *current_access = 4096;
    }
    else
    {
      *current_access = 2048;
    }
    if ( next_token() != 43 )
    {
      unget_token();
      ccm_raw_template_message(str_missing_colon_after_access_spec);
    }
  }
  return next_token_code;
}
