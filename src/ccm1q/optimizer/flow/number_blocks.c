#include "compiler_abi.h"
extern void __cdecl mark_reachable(unsigned int *);
unsigned int *__cdecl number_blocks(unsigned int *first_block);

unsigned int *__cdecl number_blocks(unsigned int *first_block)
{
  unsigned int *result;
  unsigned int *block;
  unsigned int *labelled_block;
  int ordinal;

  ordinal = 0;
  for ( block = first_block; block; block = (unsigned int *)*block )
  {
    block[14] = ordinal++;
    block[1] &= 0xFFFBFDFF;
  }
  mark_reachable(first_block);
  result = first_block;
  for ( labelled_block = first_block; labelled_block; labelled_block = (unsigned int *)*labelled_block )
  {
    if ( (labelled_block[1] & 0x20) != 0 )
    {
      labelled_block[1] |= 0x40000u;
      mark_reachable(labelled_block);
    }
    result = (unsigned int *)*labelled_block;
  }
  return result;
}
