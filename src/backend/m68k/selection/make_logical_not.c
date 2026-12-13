#include "compiler_abi.h"
#include "compiler_operators.h"

unsigned char *decay_operand(unsigned char *operand);
void cxx_lower_member_pointer_condition(SdsExpression **operand);
int derivation_has_kind16(int);
unsigned int make_unary_node(char opcode, unsigned char *operand, void *result_type);
extern SdsTypeHeader int_type_header;
int constant_is_nonzero(int node_address);
int ccm_raw_template_message(char *message);
extern char str_cannot_test_non_scalar_type[];
int make_int_constant(int value);
unsigned int header_is_scalar(unsigned char *header);

int make_logical_not(unsigned char *operand)
{
  SdsExpression *node = (SdsExpression *)decay_operand(operand);
  if (!header_is_scalar(&node->type_header.kind_qualifiers)) {
    ccm_raw_template_message(str_cannot_test_non_scalar_type);
    return make_int_constant(0);
  }

  if (node->opcode == EXPR_CONSTANT && !(node->flags & EXPR_STACK_OFFSET)) {
    int nonzero = constant_is_nonzero((int)node);
    node->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    node->type_header.derivation_count = 0;
    node->value_or_left = !nonzero;
    return (int)node;
  }

  SdsExpression *negated;
  switch (node->opcode) {
    case EXPR_LOGICAL_NOT:
      node->flags_or_third ^= 1u;
      break;
    case EXPR_COMMA:
      negated = (SdsExpression *)make_logical_not((unsigned char *)node->high_word_or_right);
      node->high_word_or_right = (unsigned int)negated;
      node->type_header = negated->type_header;
      break;
    case EXPR_CONDITIONAL:
    case EXPR_CONDITIONAL_EFFECTS: {
      SdsExpression *true_arm = (SdsExpression *)make_logical_not((unsigned char *)node->high_word_or_right);
      SdsExpression *false_arm = (SdsExpression *)make_logical_not((unsigned char *)node->flags_or_third);
      node->high_word_or_right = (unsigned int)true_arm;
      node->flags_or_third = (unsigned int)false_arm;
      node->type_header = true_arm->type_header;
      break;
    }
    default:
      if (derivation_has_kind16((int)node))
        cxx_lower_member_pointer_condition(&node);
      node = (SdsExpression *)make_unary_node(EXPR_LOGICAL_NOT, (unsigned char *)node, &int_type_header);
      node->flags_or_third = 1;
      break;
  }
  return (int)node;
}
