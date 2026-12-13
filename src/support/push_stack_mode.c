#include "compiler_abi.h"
extern unsigned int __cdecl function_mode_code(int);
extern int *__cdecl allocate_mode_stack_cell(int *);
extern int mode_stack_top;
int __cdecl push_stack_mode(int name);

int __cdecl push_stack_mode(int name)
{
  unsigned int *cell;
  unsigned int *pushed;
  int mode;

  mode = function_mode_code(name);
  if ( mode == -1 )
    return 0;
  allocate_mode_stack_cell((int *)&cell);
  pushed = cell;
  *cell = mode_stack_top;
  pushed[1] = mode;
  mode_stack_top = (int)cell;
  return 1;
}
