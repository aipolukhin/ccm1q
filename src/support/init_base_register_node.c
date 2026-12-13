#include "compiler_abi.h"
extern int __cdecl init_operand_record(int, int);
extern char base_register_node;
int __cdecl init_base_register_node(int register_id);

int __cdecl init_base_register_node(int register_id)
{
  return init_operand_record((int)&base_register_node, register_id);
}
