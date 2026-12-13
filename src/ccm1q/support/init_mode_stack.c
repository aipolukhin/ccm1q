#include "compiler_abi.h"
#include "options_file.h"
extern unsigned int *__cdecl alloc_pool_2b34_8(unsigned int *);
extern int mode_stack_top;
int init_mode_stack();

int init_mode_stack()
{
  int frame_address;

  alloc_pool_2b34_8(&mode_stack_top);
  frame_address = mode_stack_top;
  *(unsigned int *)mode_stack_top = 0;
  if ( compiler_options.encode_formal_argument_sizes )
    *(unsigned int *)(frame_address + 4) = 2;
  else
    *(unsigned int *)(frame_address + 4) = 0;
  return frame_address;
}
