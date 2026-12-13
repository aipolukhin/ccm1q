#include "compiler_abi.h"

int mark_items_one(int block)
{
  int result;
  int statement;

  result = *(unsigned int *)(block + 24);
  for ( statement = result; statement; statement = result )
  {
    if ( *(unsigned char *)(statement + 72) != 3 )
      *(unsigned char *)(statement + 72) = 1;
    result = *(unsigned int *)(statement + 4);
  }
  return result;
}
