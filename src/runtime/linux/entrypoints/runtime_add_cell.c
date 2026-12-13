#include "compiler_abi.h"

void *lib_malloc(size_t Size);
extern int crt_wildcard_tail;
extern void *crt_wildcard_head;
int crt_append_wildcard_cell(int value)
{
  unsigned int *cell;

  cell = lib_malloc(8u);
  if ( !cell )
    return -1;
  *cell = value;
  cell[1] = 0;
  if ( crt_wildcard_head )
    *(unsigned int *)(crt_wildcard_tail + 4) = cell;
  else
    crt_wildcard_head = cell;
  crt_wildcard_tail = (int)cell;
  return 0;
}
