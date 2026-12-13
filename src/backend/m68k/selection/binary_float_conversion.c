#include "compiler_abi.h"
#include "compiler_operators.h"
extern char float_rules_flag;
int __cdecl binary_float_conversion(int opcode, int left_type_class, int right_type_class);

int __cdecl binary_float_conversion(int opcode, int left_type_class, int right_type_class)
{
  int has_float;

  if ( opcode == EXPR_MULTIPLY_BYTES || opcode == EXPR_MULTIPLY_WORDS )
    return -1;
  if ( float_rules_flag )
    return 0;
  has_float = left_type_class == 8 || left_type_class == 9 || right_type_class == 8 || right_type_class == 9;
  return (opcode == EXPR_ADD || opcode == EXPR_MULTIPLY || opcode == EXPR_DIVIDE) && has_float;
}
