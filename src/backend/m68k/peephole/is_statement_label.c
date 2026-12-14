#include "compiler_abi.h"

int is_statement_label(const char *text, int length)
{
  int position;

  if ( length <= 2 || *text != '_' || (text[1] != '8' && text[1] != '9') )
    return 0;
  for ( position = 2; position < length; ++position )
  {
    if ( text[position] < '0' || text[position] > '7' )
      return 0;
  }
  return 1;
}
