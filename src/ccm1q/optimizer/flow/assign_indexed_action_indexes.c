#include "compiler_abi.h"
extern unsigned int __cdecl action_event_index(int);
int __cdecl assign_indexed_action_indexes(void *first_block);

int __cdecl assign_indexed_action_indexes(void *first_block)
{
  int result;
  int j;
  unsigned int *i;

  result = (int)first_block;
  for ( i = first_block; i; i = (unsigned int *)*i )
  {
    for ( j = i[6]; j; j = *(unsigned int *)(j + 4) )
      *(unsigned int *)(j + 24) = action_event_index(j);
    result = *i;
  }
  return result;
}
