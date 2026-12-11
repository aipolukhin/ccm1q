/* 004327f9 cxx_is_type_after_paren (READ: IDA. Uses the declarator lookahead and token replay state to recognize a parenthesized type, with the original nesting counter transitions.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *) __asm__("FUN_004323d7");
extern int next_token(void) __asm__("FUN_0041a750");
extern int __cdecl cxx_read_type_start(int *) __asm__("FUN_00433204");
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *) __asm__("FUN_00432481");
int __cdecl cxx_is_type_after_paren(void) __asm__("FUN_004327f9");

int __cdecl cxx_is_type_after_paren(void)
{
  SdsDeclaratorLookahead saved;
  int looks_like_type = 0;
  cxx_begin_declarator_lookahead(&saved);
  if ( next_token() == 13 )
  {
    int token = next_token();
    if ( token == 5 || token == 7 )
      looks_like_type = 1;
    else if ( token == 57 )
    {
      if ( cxx_read_type_start(&token) && (token = next_token(), token != 15) )
      {
        if ( token == 13 )
        {
          int depth = 1;
          while ( 1 )
          {
            token = next_token();
            if ( token == 63 )
              break;
            /* 00432895 tests the decremented depth and 004328ba decrements again if it continues. */
            if ( token == 14 && !--depth )
              break;
            if ( token == 13 )
              ++depth;
            else if ( token == 14 )
              --depth;
          }
          if ( token != 63 )
          {
            token = next_token();
            looks_like_type = token == 14 || token == 13 || token == 15;
          }
        }
      }
      else
        looks_like_type = 1;
    }
  }
  cxx_restore_declarator_lookahead(&saved);
  return looks_like_type;
}
