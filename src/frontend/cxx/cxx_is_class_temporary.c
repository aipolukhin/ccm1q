/* Checks for an aggregate comma expression whose right operand dereferences a symbol with both temporary flags set. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "compiler_operators.h"

int cxx_is_class_temporary(const SdsExpression *expression)
{
  if ( !is_struct_or_union_type(&expression->type_header) || expression->opcode != EXPR_COMMA )
    return 0;
  const SdsExpression *indirection = expression->right_operand;
  if ( indirection->opcode != EXPR_INDIRECTION )
    return 0;
  const SdsExpression *symbol_expression = indirection->left_operand;
  if ( symbol_expression->opcode != EXPR_VARIABLE )
    return 0;
  const SdsSymbol *symbol = (const SdsSymbol *)symbol_expression->value_or_left;
  return (symbol->flags & 0x108) == 0x108;
}
