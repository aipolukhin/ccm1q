#include "compiler_abi.h"
#include "compiler_operators.h"

unsigned char *decay_operand(unsigned char *);
int arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
SdsExpression *make_unary_node(unsigned char, unsigned int, unsigned int *);
unsigned int negate_fp(unsigned int *, unsigned int *);
int ccm_header_is_floating(unsigned char *);
void normalize_constant(SdsExpression *node);
int report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_negate[];
int make_int_constant(int);
SdsExpression *make_negate(SdsExpression *operand)
{
  SdsTypeHeader promoted_type;
  SdsExpression *promoted_node;
  SdsExpression *decayed_operand;
  SdsExpression *promoted_operand;

  decayed_operand = (SdsExpression *)decay_operand(operand);
  promoted_node = decayed_operand;
  promoted_type.kind_qualifiers = arithmetic_conversion_code(&decayed_operand->type_header, &decayed_operand->type_header);
  if ( promoted_type.kind_qualifiers )
  {
    promoted_type.derivation_count = 0;
    promoted_operand = backend_convert_expression_type(decayed_operand, &promoted_type);
    promoted_node = promoted_operand;
    if ( promoted_operand->opcode != EXPR_CONSTANT || (promoted_node->flags & 8) != 0 )
    {
      return make_unary_node(EXPR_NEGATE, (unsigned int)promoted_operand, promoted_node);
    }
    else
    {
      if ( ccm_header_is_floating(&promoted_type) )
        negate_fp(&promoted_node->value_or_left, &promoted_node->value_or_left);
      else
        promoted_node->value_or_left = -promoted_node->value_or_left;
      normalize_constant(promoted_node);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_negate);
    return (SdsExpression *)make_int_constant(0);
  }
  return promoted_operand;
}
