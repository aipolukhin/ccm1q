/* 0045519a expect_token (READ: next_token must be the given token, else unget and 'missing %c') */
#include "ccm1q_raw.h"
extern int next_token() __asm__("FUN_0041a750");
extern int unget_token() __asm__("FUN_0041a869");
extern int __cdecl report_error_with_value(char *Format, int) __asm__("FUN_00490090");
extern char str_missing[] __asm__("s_missing_'%c'_004a7bdc");
int __cdecl expect_token(int expected) __asm__("FUN_0045519a");

int __cdecl expect_token(int expected)
{
  int result; // eax
  char character; // [esp+10h] [ebp-4h]

  result = next_token();
  if ( result != expected )
  {
    unget_token();
    switch ( expected )
    {
      case 13:
        character = 40;
        break;
      case 14:
        character = 41;
        break;
      case 16:
        character = 93;
        break;
      case 32:
        character = 59;
        break;
      case 39:
        character = 123;
        break;
      case 40:
        character = 125;
        break;
      case 43:
        character = 58;
        break;
      case 44:
        character = 44;
        break;
      default:
        character = 32;
        break;
    }
    return report_error_with_value(str_missing, character);
  }
  return result;
}
