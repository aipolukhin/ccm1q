#include "compiler_abi.h"
extern unsigned int *__cdecl make_chunk_iterator(unsigned int *, unsigned int, unsigned int);
unsigned int *__cdecl previous_chunk_iterator(unsigned int *previous_iterator, unsigned int *iterator);

unsigned int *__cdecl previous_chunk_iterator(unsigned int *previous_iterator, unsigned int *iterator)
{
  unsigned int *made_iterator;
  unsigned int made_buffer[4];
  unsigned int index_before;
  unsigned int chunk;
  int relative_before;
  unsigned int owner;

  index_before = *iterator - 1;
  if ( iterator[2] )
  {
    relative_before = iterator[2] - 1;
    chunk = iterator[1];
    owner = iterator[3];
    *previous_iterator = index_before;
    previous_iterator[1] = chunk;
    previous_iterator[2] = relative_before;
    previous_iterator[3] = owner;
  }
  else
  {
    made_iterator = make_chunk_iterator(made_buffer, iterator[3], index_before);
    *previous_iterator = *made_iterator;
    previous_iterator[1] = made_iterator[1];
    previous_iterator[2] = made_iterator[2];
    previous_iterator[3] = made_iterator[3];
  }
  return previous_iterator;
}
