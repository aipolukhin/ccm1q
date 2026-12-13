#include "compiler_abi.h"
extern int __cdecl init_operand_record(SdsExpression *record, int register_id);
extern SdsExpression base_register_node;
int __cdecl init_base_register_node(int register_id);

int __cdecl init_base_register_node(int register_id)
{
  return init_operand_record(&base_register_node, register_id);
}
