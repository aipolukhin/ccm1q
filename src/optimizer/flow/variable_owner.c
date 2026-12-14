#include "compiler_abi.h"
#include "object_uses.h"
#include "symbol_kinds.h"

SdsExpression *make_variable_node(int symbol_address);
SdsSourceScopeOwner *variable_owner(signed char flags, SdsSymbol *symbol)
{
  symbol->flags |= SDS_SYMBOL_REFERENCED;
  SdsExpression *variable = make_variable_node((int)symbol);
  return get_expression_owner(variable, flags, symbol);
}
