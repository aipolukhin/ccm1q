#include "compiler_abi.h"
#include "expression_operands.h"

unsigned int make_symbol_reference(int, int, int);
int make_symbol_value(int symbol, int reference_type, int reference_offset)
{
  SdsExpression *reference;

  reference = (SdsExpression *)make_symbol_reference(symbol, reference_type, reference_offset);
  return (int)make_indirection(reference);
}
