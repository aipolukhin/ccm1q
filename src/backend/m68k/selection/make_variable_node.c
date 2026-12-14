#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsExpression *make_variable_node(SdsSymbol *symbol)
{
  SdsExpression *variable_node;

  variable_node = allocate_expression();
  variable_node->opcode = EXPR_VARIABLE;
  make_pointer_type(&symbol->type_header,
                    &variable_node->type_header);
  variable_node->symbol = symbol;
  variable_node->symbol_addend = 0;
  return variable_node;
}
