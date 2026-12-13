#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl header_is_bit_field(unsigned char *);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl make_typed_constant(int, unsigned int *);
extern int low_bit_masks[34];
extern SdsExpression *__cdecl make_bitwise_expression(int opcode, SdsTypeHeader *type_header, SdsTypeHeader *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl make_logical_not(unsigned char *);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern int __cdecl crunch(ccm1q_expression_view *node, SdsInstructionRule *rule, int, int *, int, int *);
int __cdecl test_bit_field(int test_node, int crunch_flags);

int __cdecl test_bit_field(int test_node, int crunch_flags)
{
  int container_bits;
  SdsTypeHeader *mask_constant;
  SdsExpression *masked;
  unsigned char *not_masked;
  int field_bits;
  SdsTypeHeader *field_operand;
  SdsTypeHeader container_type;
  SdsTypeHeader *field_view;
  int field_shift;
  SdsExpression *truth_value;

  field_view = (SdsTypeHeader *)test_node;
  if ( *(unsigned char *)(test_node + 10) != 34 )
    return 0;
  field_operand = (SdsTypeHeader *)field_view[3].derivation_table;
  field_view = field_operand;
  if ( !header_is_bit_field(field_operand) )
    return 0;
  field_bits = backend_type_size_bytes(field_view);
  container_type.kind_qualifiers = bit_field_kind_code(field_view);
  container_type.derivation_count = 0;
  container_bits = 8 * ccm_type_widths[container_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK];
  field_shift = container_bits - (field_bits + (unsigned char)(ccm_header_mode_word(field_view) >> 16));
  copy_words8(field_operand, &container_type);
  mask_constant = (SdsTypeHeader *)make_typed_constant(low_bit_masks[field_bits] << field_shift, &container_type);
  masked = make_bitwise_expression(EXPR_BITWISE_AND, field_operand, mask_constant);
  truth_value = backend_convert_expression_type(masked, &container_type);
  not_masked = (unsigned char *)make_logical_not(truth_value);
  truth_value = (SdsExpression *)make_logical_not(not_masked);
  copy_words8(&container_type, (unsigned int *)test_node);
  copy_words48((ccm1q_expression_view *)test_node, (const ccm1q_expression_view *)truth_value);
  copy_words8((unsigned int *)test_node, &container_type);
  crunch((ccm1q_expression_view *)test_node, 0, crunch_flags, 0, 0, 0);
  return 1;
}
