#include "compiler_abi.h"
extern int allocation_list_tail;
extern int allocation_list_head;
int __cdecl append_allocation(int binding);

int __cdecl append_allocation(int binding)
{
  *(unsigned int *)(binding + 16) = 0;
  if ( allocation_list_tail )
    *(unsigned int *)(allocation_list_tail + 16) = binding;
  else
    allocation_list_head = binding;
  allocation_list_tail = binding;
  return binding;
}
