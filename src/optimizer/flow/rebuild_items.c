#include "compiler_abi.h"
extern int *__cdecl rebuild_block_items(unsigned int *);
unsigned int *__cdecl rebuild_items(unsigned int *first_block);

unsigned int *__cdecl rebuild_items(unsigned int *first_block)
{
  unsigned int *result;
  unsigned int *block;

  result = first_block;
  for ( block = first_block; block; block = (unsigned int *)*block )
  {
    rebuild_block_items(block);
    result = (unsigned int *)*block;
  }
  return result;
}
