#include "compiler_abi.h"
unsigned int *__cdecl next_chunk_iterator(unsigned int *next_iterator, unsigned int *iterator);

unsigned int *__cdecl next_chunk_iterator(unsigned int *next_iterator, unsigned int *iterator)
{
  int chunk;
  unsigned int relative;
  int owner;

  relative = iterator[2] + 1;
  if ( *(unsigned int *)(iterator[1] + 4) > relative )
  {
    chunk = iterator[1];
  }
  else
  {
    chunk = *(unsigned int *)iterator[1];
    relative = 0;
  }
  owner = iterator[3];
  *next_iterator = *iterator + 1;
  next_iterator[1] = chunk;
  next_iterator[2] = relative;
  next_iterator[3] = owner;
  return next_iterator;
}
