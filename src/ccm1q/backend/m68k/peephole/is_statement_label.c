#include "compiler_abi.h"
int __cdecl is_statement_label(unsigned char *text, int length);

int __cdecl is_statement_label(unsigned char *text, int length)
{
  int position;

  if ( length <= 2 || *text != 95 || text[1] != 56 && text[1] != 57 )
    return 0;
  for ( position = 2; position < length; ++position )
  {
    if ( (char)text[position] < 48 || (char)text[position] > 55 )
      return 0;
  }
  return 1;
}
