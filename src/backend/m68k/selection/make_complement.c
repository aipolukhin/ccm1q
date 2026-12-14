#include "compiler_abi.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "compiler_operators.h"

int arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
void normalize_constant(SdsExpression *node);
int report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char complement_diagnostic_operator[];
SdsExpression *make_complement(SdsExpression *node)
{
  SdsTypeHeader complement_type;
  SdsTypeHeader *operand_type;
  SdsExpression *decayed_operand;
  SdsExpression *converted_operand;

  decayed_operand = decay_operand(node);
  operand_type = &decayed_operand->type_header;
  complement_type.kind_qualifiers = arithmetic_conversion_code(&decayed_operand->type_header, &decayed_operand->type_header);
  if ( complement_type.kind_qualifiers && ccm_header_is_integer(operand_type) )
  {
    complement_type.derivation_count = 0;
    converted_operand = backend_convert_expression_type(decayed_operand, &complement_type);
    operand_type = &converted_operand->type_header;
    if ( !expression_is_literal(converted_operand) )
    {
      return make_unary_node(EXPR_COMPLEMENT, converted_operand, operand_type);
    }
    else
    {
      converted_operand->constant_word = ~converted_operand->constant_word;
      normalize_constant(converted_operand);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)complement_diagnostic_operator);
    return make_int_constant(0);
  }
  return converted_operand;
}
