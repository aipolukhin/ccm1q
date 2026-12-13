#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_unary_node(unsigned char, unsigned int, unsigned int *);
extern void __cdecl normalize_constant(SdsExpression *node);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char complement_diagnostic_operator[];
extern int __cdecl make_int_constant(int);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
SdsExpression *__cdecl make_complement(SdsExpression *node);

SdsExpression *__cdecl make_complement(SdsExpression *node)
{
  SdsTypeHeader complement_type;
  SdsTypeHeader *operand_type;
  SdsExpression *decayed_operand;
  SdsExpression *converted_operand;

  decayed_operand = (SdsExpression *)decay_operand(node);
  operand_type = &decayed_operand->type_header;
  complement_type.kind_qualifiers = arithmetic_conversion_code(&decayed_operand->type_header, &decayed_operand->type_header);
  if ( complement_type.kind_qualifiers && ccm_header_is_integer(operand_type) )
  {
    complement_type.derivation_count = 0;
    converted_operand = backend_convert_expression_type(decayed_operand, &complement_type);
    operand_type = &converted_operand->type_header;
    if ( converted_operand->opcode != EXPR_CONSTANT || (*(unsigned short *)&operand_type[1].kind_qualifiers & 8) != 0 )
    {
      return make_unary_node(EXPR_COMPLEMENT, (unsigned int)converted_operand, operand_type);
    }
    else
    {
      operand_type[3].derivation_table = (SdsDerivationEntry *)~(int)operand_type[3].derivation_table;
      normalize_constant((SdsExpression *)operand_type);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)complement_diagnostic_operator);
    return (SdsExpression *)make_int_constant(0);
  }
  return converted_operand;
}
