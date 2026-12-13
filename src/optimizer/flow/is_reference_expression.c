#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern SdsExpression *cxx_find_indirection_operand(const SdsExpression *);
extern int cxx_is_class_conditional(const SdsExpression *);
int is_reference_expression(int node_address)
{
  const SdsExpression *node = (const SdsExpression *)node_address;
  return node->opcode == EXPR_INDIRECTION || node->opcode == EXPR_REGISTER
      || (compiler_options.dialect && (cxx_find_indirection_operand(node) || cxx_is_class_conditional(node)));
}
