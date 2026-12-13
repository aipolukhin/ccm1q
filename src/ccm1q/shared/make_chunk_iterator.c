#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_chmake[];
unsigned int *__cdecl make_chunk_iterator(unsigned int *iterator, unsigned int owner, unsigned int index);

unsigned int *__cdecl make_chunk_iterator(unsigned int *iterator, unsigned int owner, unsigned int index)
{
  unsigned int whole_index;
  unsigned int *i;

  whole_index = index;
  for ( i = *(unsigned int **)(owner + 44); i && i[1] <= index; i = (unsigned int *)*i )
    index -= i[1];
  if ( !i )
    ccm_template_error(str_chmake);
  *iterator = whole_index;
  iterator[1] = (unsigned int)i;
  iterator[2] = index;
  iterator[3] = owner;
  return iterator;
}
