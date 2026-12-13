#include "compiler_abi.h"
extern int __cdecl init_operand_record(SdsExpression *record, int register_id);
extern SdsExpression stack_pointer_node;
extern SdsExpression frame_pointer_node;
int init_frame_register_nodes();

int init_frame_register_nodes()
{
  init_operand_record(&stack_pointer_node, 15);
  return init_operand_record(&frame_pointer_node, 14);
}
