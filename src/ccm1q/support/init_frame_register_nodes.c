#include "compiler_abi.h"
extern unsigned int __cdecl init_operand_record(void *, int);
extern char stack_pointer_node;
extern char frame_pointer_node;
int init_frame_register_nodes();

int init_frame_register_nodes()
{
  init_operand_record(&stack_pointer_node, 15);
  return init_operand_record(&frame_pointer_node, 14);
}
