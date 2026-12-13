#include "compiler_abi.h"
int __cdecl copy_token_text(int token, unsigned char *out_text, int capacity);

int __cdecl copy_token_text(int token, unsigned char *out_text, int capacity)
{
  unsigned int *cell;
  unsigned int *next_cell;
  int copied;
  unsigned char *text;
  int remaining;

  text = (unsigned char *)(token + 16);
  copied = 0;
  next_cell = *(unsigned int **)(token + 12);
  for ( remaining = capacity - 1; remaining > 0; --remaining )
  {
    while ( !*text && next_cell )
    {
      cell = next_cell;
      next_cell = (unsigned int *)*next_cell;
      text = cell + 1;
    }
    if ( !*text )
      break;
    *out_text++ = *text++;
    ++copied;
  }
  *out_text = 0;
  return copied;
}
