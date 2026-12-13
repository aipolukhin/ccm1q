#include "compiler_abi.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_binary_folded(int opcode, SdsExpression *first, SdsExpression *second);
SdsExpression *__cdecl make_binary_converted(int opcode, SdsExpression *first, SdsExpression *second);

SdsExpression *__cdecl make_binary_converted(int opcode, SdsExpression *first, SdsExpression *second)
{
  SdsExpression *converted_first;
  SdsExpression *converted_second;
  SdsTypeHeader target_type;
  SdsExpression *decayed_first;
  SdsExpression *decayed_second;

  decayed_first = (SdsExpression *)decay_operand(first);
  decayed_second = (SdsExpression *)decay_operand(second);
  target_type.kind_qualifiers = arithmetic_conversion_code(&decayed_first->type_header, &decayed_second->type_header);
  target_type.derivation_count = 0;
  converted_second = backend_convert_expression_type(decayed_second, &target_type);
  converted_first = backend_convert_expression_type(decayed_first, &target_type);
  return make_binary_folded(opcode, converted_first, converted_second);
}
