#include "compiler_abi.h"
#include "options_file.h"
extern unsigned int *__cdecl allocate_mode_stack_cell(unsigned int *);
extern int mode_stack_top;
int init_mode_stack();

int init_mode_stack()
{
  int frame_address;

  allocate_mode_stack_cell(&mode_stack_top);
  frame_address = mode_stack_top;
  *(unsigned int *)mode_stack_top = 0;
  if ( compiler_options.encode_formal_argument_sizes )
    *(unsigned int *)(frame_address + 4) = 2;
  else
    *(unsigned int *)(frame_address + 4) = 0;
  return frame_address;
}
