#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsExpression *make_variable_node(int symbol_entry)
{
  SdsExpression *variable_node;

  variable_node = allocate_expression();
  variable_node->opcode = EXPR_VARIABLE;
  make_pointer_type(&((SdsSymbol *)symbol_entry)->type_header,
                    &variable_node->type_header);
  variable_node->symbol = (SdsSymbol *)symbol_entry;
  variable_node->symbol_addend = 0;
  return variable_node;
}
