#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *node);
SdsExpression *make_symbol_node(SdsDerivationEntry *symbol, SdsTypeHeader *source)
{
  SdsExpression *allocated;
  SdsExpression *node = (allocated = allocate_expression());

  node->opcode = EXPR_SYMBOL;
  node->value_or_left = (unsigned int)symbol;
  node->high_word_or_right = 0;
  make_pointer_type(source, &node->type_header);
  return allocated;
}
