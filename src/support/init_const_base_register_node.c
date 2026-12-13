#include "compiler_abi.h"
extern int __cdecl init_operand_record(SdsExpression *record, int register_id);
extern SdsExpression second_frame_base_node;
int __cdecl init_const_base_register_node(int register_index);

int __cdecl init_const_base_register_node(int register_index)
{
  return init_operand_record(&second_frame_base_node, register_index);
}
