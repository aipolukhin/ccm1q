#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *node);
SdsExpression *make_symbol_node(SdsSymbol *symbol, SdsTypeHeader *source)
{
  SdsExpression *node = allocate_expression();

  node->opcode = EXPR_SYMBOL;
  node->symbol = symbol;
  node->symbol_addend = 0;
  make_pointer_type(source, &node->type_header);
  return node;
}
