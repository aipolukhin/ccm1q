/* ASSIGN(node, REG r) */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int __cdecl make_register_node(int, unsigned int *);
extern int __cdecl make_node(char, int, int, int);
int __cdecl ccm_make_register_store(int expression, int register_index);

int __cdecl ccm_make_register_store(int expression, int register_index)
{
  int register_node;
  SdsTypeHeader transfer_type;

  copy_words8((unsigned int *)&transfer_type, (const unsigned int *)expression);
  register_node = make_register_node(register_index, (unsigned int *)&transfer_type);
  return make_node(EXPR_ASSIGN, expression, register_node, (int)&transfer_type);
}
