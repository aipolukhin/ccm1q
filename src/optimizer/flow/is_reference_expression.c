#include "compiler_abi.h"
#include "expression_evaluation.h"
#include "options_file.h"
#include "compiler_operators.h"

SdsExpression *cxx_find_indirection_operand(const SdsExpression *);
int cxx_is_class_conditional(const SdsExpression *);
int is_reference_expression(const SdsExpression *node)
{
  return node->opcode == EXPR_INDIRECTION || node->opcode == EXPR_REGISTER
      || (compiler_options.dialect && (cxx_find_indirection_operand(node) || cxx_is_class_conditional(node)));
}
