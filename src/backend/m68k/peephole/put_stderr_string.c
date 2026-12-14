#include "compiler_abi.h"

int put_stderr_char(int Character);
int put_stderr_string(const char *text)
{
  int result;
  const char *character_at;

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
