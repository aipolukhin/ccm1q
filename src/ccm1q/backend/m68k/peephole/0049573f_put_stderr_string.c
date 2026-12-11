/* 0049573f put_stderr_string (READ: put_stderr_char for each character of the text) */
#include "ccm1q_raw.h"
extern int __cdecl put_stderr_char(int Character) __asm__("FUN_00495700");
int __cdecl put_stderr_string(char *text) __asm__("FUN_0049573f");

int __cdecl put_stderr_string(char *text)
{
  int result; // eax
  char *character_at; // [esp+Ch] [ebp-4h]

  while ( 1 )
  {
    result = *text;
    if ( !*text )
      break;
    character_at = text++;
    put_stderr_char(*character_at);
  }
  return result;
}
