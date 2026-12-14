/* Prepend an argument while preserving the order of the existing operands. */
#include "compiler_abi.h"
#include "cxx_record_types.h"
#include "driver_diagnostics.h"
#include "expression_operands.h"
#include "compiler_operators.h"

extern char str_insea[];
SdsExpression *cxx_prepend_call_argument(SdsExpression *new_argument, SdsExpression *argument_tree)
{
  SdsExpression *leading_argument;
  SdsExpression *prepended_pair;
  SdsExpression *leading_pair;

  if ( !argument_tree )
    return new_argument;
  leading_argument = argument_tree;
  leading_pair = 0;
  while ( leading_argument && leading_argument->opcode == EXPR_COMMA_KEEP_OPERANDS )
  {
    leading_pair = leading_argument;
    leading_argument = leading_argument->left_operand;
  }
  if ( !leading_argument )
    report_internal_error(str_insea);
  prepended_pair = make_binary_node(EXPR_COMMA_KEEP_OPERANDS, new_argument, leading_argument, &leading_argument->type_header);
  if ( !leading_pair )
    return prepended_pair;
  leading_pair->left_operand = prepended_pair;
  return argument_tree;
}
