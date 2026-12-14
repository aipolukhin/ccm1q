/* Count the arguments in an argument-list expression. */
#include "compiler_abi.h"
#include "compiler_operators.h"

int cxx_argument_tree_count(const SdsExpression *arguments)
{
  if ( !arguments )
    return 0;
  int count = 1;
  while ( arguments && arguments->opcode == EXPR_COMMA_KEEP_OPERANDS )
  {
    ++count;
    arguments = arguments->right_operand;
  }
  return count;
}
