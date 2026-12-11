/* 00432fb7 cxx_scan_declarator_tokens (READ: IDA. Scans pointer, qualification and suffix tokens to distinguish a declarator from an expression.) */
#include "ccm1q_raw.h"
extern int next_token() __asm__("FUN_0041a750");
extern int cxx_scan_declarator_brackets(void) __asm__("FUN_00433662");
int __cdecl cxx_scan_declarator_tokens(int open_parentheses) __asm__("FUN_00432fb7");

int __cdecl cxx_scan_declarator_tokens(int open_parentheses)
{
  int result;
  int bracket_kind;
  int first_token;
  int suffix_token;
  int qualified_token;

  first_token = next_token();
  while ( first_token == 7 || first_token == 5 || first_token == 13 )
  {
    if ( first_token == 13 )
    {
      ++open_parentheses;
      first_token = next_token();
    }
    else
    {
      first_token = next_token();
      if ( first_token == 70 || first_token == 96 )
        return 1;
    }
  }
  if ( first_token == 70 || first_token == 96 )
    return 1;
  if ( first_token != 57 )
    return 0;
  while ( 1 )
  {
    suffix_token = next_token();
    if ( suffix_token != 53 )
      break;
    qualified_token = next_token();
    if ( qualified_token == 7 )
      return 1;
    if ( qualified_token != 57 )
      return 0;
  }
  while ( 1 )
  {
    if ( suffix_token != 13 && suffix_token != 15 )
    {
      if ( suffix_token != 14 )
        break;
      if ( !open_parentheses-- )
        break;
    }
    if ( suffix_token == 13 )
      return 1;
    if ( suffix_token == 15 )
    {
      bracket_kind = cxx_scan_declarator_brackets();
      if ( !bracket_kind )
        return 0;
      if ( bracket_kind < 0 )
        return 1;
    }
    suffix_token = next_token();
  }
  switch ( suffix_token )
  {
    case 11:
    case 32:
    case 70:
    case 96:
      result = 1;
      break;
    case 44:
      result = cxx_scan_declarator_tokens(0);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
