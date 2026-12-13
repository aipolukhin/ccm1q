#include "compiler_abi.h"
extern int __cdecl init_operand_record(int, int);
extern char second_frame_base_node;
int __cdecl init_const_base_register_node(int register_index);

int __cdecl init_const_base_register_node(int register_index)
{
  return init_operand_record((int)&second_frame_base_node, register_index);
}
