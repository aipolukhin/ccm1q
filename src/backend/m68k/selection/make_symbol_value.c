#include "expression_operands.h"

SdsExpression *make_symbol_value(SdsSymbol *symbol, SdsTypeHeader *type_header, int clear_const)
{
  return make_indirection(make_symbol_reference(symbol, type_header, clear_const));
}
