#include "compiler_abi.h"
#include "m68k_selection.h"
#include "expression_operands.h"
#include "type_queries.h"
#include "record_copy.h"
#include "compiler_operators.h"

int backend_type_size_bytes(SdsTypeHeader *type_header);
unsigned char bit_field_kind_code(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
extern int low_bit_masks[34];
SdsExpression *make_bitwise_expression(int opcode, SdsTypeHeader *type_header, SdsTypeHeader *);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int test_bit_field(SdsExpression *test_node, int crunch_flags)
{
  int container_bits;
  SdsTypeHeader *mask_constant;
  SdsExpression *masked;
  SdsExpression *negated_test;
  int field_bits;
  SdsTypeHeader *field_operand;
  SdsTypeHeader container_type;
  int field_shift;
  SdsExpression *truth_value;

  if ( test_node->opcode != EXPR_TEST_VALUE )
    return 0;
  field_operand = &test_node->left_operand->type_header;
  if ( !header_is_bit_field(field_operand) )
    return 0;
  field_bits = backend_type_size_bytes(field_operand);
  container_type.kind_qualifiers = bit_field_kind_code(field_operand);
  container_type.derivation_count = 0;
  container_bits = 8 * ccm_type_widths[container_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK];
  field_shift = container_bits - (field_bits + (unsigned char)(ccm_header_mode_word(field_operand) >> 16));
  copy_type_header(field_operand, &container_type);
  mask_constant = (SdsTypeHeader *)make_typed_constant(low_bit_masks[field_bits] << field_shift, &container_type);
  masked = make_bitwise_expression(EXPR_BITWISE_AND, field_operand, mask_constant);
  truth_value = backend_convert_expression_type(masked, &container_type);
  negated_test = make_logical_not(truth_value);
  truth_value = make_logical_not(negated_test);
  copy_type_header(&container_type, &test_node->type_header);
  copy_expression_record(test_node, truth_value);
  copy_type_header(&test_node->type_header, &container_type);
  select_expression(test_node, 0, crunch_flags, 0, 0, 0);
  return 1;
}
