#include "compiler_abi.h"
extern int __cdecl put_stderr_char(int Character);
int __cdecl put_stderr_string(char *text);

int __cdecl put_stderr_string(char *text)
{
  int result;
  char *character_at;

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
