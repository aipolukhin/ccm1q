/* Prepend an argument while preserving the order of the existing operands. */
#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

char ccm_template_error(char *message) __attribute__((noreturn));
extern char str_insea[];
SdsExpression *cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree)
{
  SdsExpression *leading_argument;
  SdsExpression *prepended_pair;
  SdsExpression *leading_pair;

  if ( !argument_tree )
    return (SdsExpression *)new_argument;
  leading_argument = (SdsExpression *)argument_tree;
  leading_pair = 0;
  while ( leading_argument && leading_argument->opcode == EXPR_COMMA_KEEP_OPERANDS )
  {
    leading_pair = leading_argument;
    leading_argument = (SdsExpression *)leading_argument->value_or_left;
  }
  if ( !leading_argument )
    ccm_template_error(str_insea);
  prepended_pair = make_binary_node(EXPR_COMMA_KEEP_OPERANDS, (SdsExpression *)new_argument, leading_argument, &leading_argument->type_header);
  if ( !leading_pair )
    return prepended_pair;
  leading_pair->value_or_left = (unsigned int)prepended_pair;
  return (SdsExpression *)argument_tree;
}
