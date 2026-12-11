/* 00433662 cxx_scan_declarator_brackets (READ: IDA. Distinguishes an empty bracket pair, an accepted bracketed form and a delimiter or expression that invalidates the declarator lookahead.) */
#include "ccm1q_raw.h"
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl cxx_read_type_start(int *token_in_out) __asm__("FUN_00433204");
int __cdecl cxx_scan_declarator_brackets(void) __asm__("FUN_00433662");

int __cdecl cxx_scan_declarator_brackets(void)
{
  int token_in_out;

  token_in_out = next_token();
  if ( token_in_out == 16 )
    return -1;
  while ( token_in_out == 13 )
    token_in_out = next_token();
  if ( token_in_out != 57 && token_in_out != 60 )
    return 0;
  if ( token_in_out == 57 )
  {
    cxx_read_type_start(&token_in_out);
    if ( token_in_out != 57 )
      return 0;
  }
  token_in_out = next_token();
  if ( token_in_out == 13 )
    return 0;
  while ( token_in_out != 16 )
  {
    if ( token_in_out == 63 )
      return 0;
    token_in_out = next_token();
  }
  return 1;
}
