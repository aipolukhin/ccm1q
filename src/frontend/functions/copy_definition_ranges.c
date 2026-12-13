#include "compiler_abi.h"
unsigned int *__cdecl copy_definition_ranges(unsigned int *first_block);

unsigned int *__cdecl copy_definition_ranges(unsigned int *first_block)
{
  unsigned int *next_block;
  unsigned int *definition_item;
  int statement;
  unsigned int *block;

  next_block = first_block;
  for ( block = first_block; block; block = (unsigned int *)*block )
  {
    for ( statement = block[6]; statement; statement = *(unsigned int *)(statement + 4) )
    {
      for ( definition_item = *(unsigned int **)(statement + 28); definition_item; definition_item = (unsigned int *)*definition_item )
      {
        /* Only definition items carry the two range words in this phase. */
        if ( !definition_item[3] )
        {
          definition_item[5] = *(unsigned int *)(definition_item[4] + 88);
          definition_item[6] = *(unsigned int *)(definition_item[4] + 92);
        }
      }
    }
    next_block = (unsigned int *)*block;
  }
  return next_block;
}
