#include "compiler_abi.h"
extern void *__cdecl runtime_malloc(size_t Size);
extern int runtime_list_tail_address;
extern void *runtime_list_head;
int __cdecl runtime_add_cell(int value);

int __cdecl runtime_add_cell(int value)
{
  unsigned int *cell;

  cell = runtime_malloc(8u);
  if ( !cell )
    return -1;
  *cell = value;
  cell[1] = 0;
  if ( runtime_list_head )
    *(unsigned int *)(runtime_list_tail_address + 4) = cell;
  else
    runtime_list_head = cell;
  runtime_list_tail_address = (int)cell;
  return 0;
}
