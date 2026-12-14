/* ASSIGN(node, REG r) */
#include "compiler_abi.h"
#include "record_copy.h"
#include "compiler_operators.h"

int make_register_node(int, unsigned int *);
int make_node(char, int, int, int);
int ccm_make_register_store(int expression, int register_index)
{
  int register_node;
  SdsTypeHeader transfer_type;

  copy_type_header(&transfer_type, (const unsigned int *)expression);
  register_node = make_register_node(register_index, (unsigned int *)&transfer_type);
  return make_node(EXPR_ASSIGN, expression, register_node, (int)&transfer_type);
}
