#include "compiler_abi.h"
extern unsigned int __cdecl allocate_index_chunk(int *);
int __cdecl append_index_entry(unsigned int *list, int entry_value);

int __cdecl append_index_entry(unsigned int *list, int entry_value)
{
  int result;
  int new_chunk;
  int tail;

  if ( !list[1] )
  {
    allocate_index_chunk(list);
    list[1] = *list;
  }
  if ( *(unsigned short *)(list[1] + 4) == 62 )
  {
    allocate_index_chunk(&new_chunk);
    *(unsigned int *)list[1] = new_chunk;
    list[1] = new_chunk;
  }
  tail = list[1];
  *(unsigned int *)(tail + 4 * *(unsigned short *)(tail + 4) + 8) = entry_value;
  result = tail;
  ++*(unsigned short *)(tail + 4);
  return result;
}
