/* ASSIGN(REG r, node) */
#include "compiler_abi.h"
#include "compiler_operators.h"

unsigned int copy_words8(unsigned int *, const unsigned int *);
int make_register_node(int, unsigned int *);
int make_node(char, int, int, int);
int ccm_make_register_load(int expression, int register_index)
{
  int register_node;
  SdsTypeHeader transfer_type;

  copy_words8((unsigned int *)&transfer_type, (const unsigned int *)expression);
  register_node = make_register_node(register_index, (unsigned int *)&transfer_type);
  return make_node(EXPR_ASSIGN, register_node, expression, (int)&transfer_type);
}
