#include "compiler_abi.h"
#include "compiler_operators.h"
extern char float_rules_flag;
int __cdecl unary_float_conversion(int opcode, int type_class);

int __cdecl unary_float_conversion(int opcode, int type_class)
{
  if ( float_rules_flag )
    return 0;
  if ( opcode != EXPR_NEGATE )
    return 0;
  return type_class == 8 || type_class == 9;
}
