#include "compiler_abi.h"
#include "expression_operands.h"
#include "bit_field_layout.h"

int ccm_header_is_integer(SdsTypeHeader *type_header);
int header_is_pointer(SdsTypeHeader *type_header);
int header_is_bit_field(unsigned char *header_bytes);
int backend_type_size_bytes(SdsTypeHeader *type_header);
unsigned char bit_field_kind_code(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
extern int low_bit_masks[34];
int make_typed_constant(int value, const SdsTypeHeader *type);
SdsExpression *make_bitwise_expression(int opcode, SdsTypeHeader *type_header, SdsTypeHeader *);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int make_int_constant(int);
extern SdsTypeHeader shift_count_type;
int make_node(char opcode, int left, int right, int type);
int make_shift_expression(int opcode, SdsTypeHeader *value, SdsTypeHeader *count);
int crunch(ccm1q_expression_view *node, SdsInstructionRule *rule, int, int *, int, int *);
SdsExpression *make_assignment(int, SdsExpression *, SdsExpression *);
int assign_bit_field(int assign_node)
{
  unsigned int container_bits;
  SdsTypeHeader *mask_constant;
  SdsExpression *masked_value;
  SdsTypeHeader *shift_constant;
  SdsExpression *shifted_constant;
  SdsExpression *shift_count;
  SdsExpression *shift_count_converted;
  SdsExpression *clear_mask_constant;
  SdsExpression *clear_mask;
  SdsExpression *extract_shift_count;
  SdsExpression *extract_shift_converted;
  unsigned int field_width_constant;
  int field_bits;
  SdsExpression *destination_field;
  SdsExpression *merged_assignment;
  SdsExpression *source_field;
  SdsExpression *extract_node;
  SdsTypeHeader target_type;
  int container_kind;
  SdsExpression *assignment = (SdsExpression *)assign_node;
  unsigned int field_shift;
  int needs_clear;
  SdsExpression *assigned_value;
  int field_mask;
  SdsTypeHeader *field_view;

  if ( assignment->opcode != EXPR_ASSIGN || (!ccm_header_is_integer(&assignment->type_header) && !header_is_pointer(&assignment->type_header)) )
    return 0;
  destination_field = (SdsExpression *)assignment->value_or_left;
  assigned_value = (SdsExpression *)assignment->high_word_or_right;
  field_view = &destination_field->type_header;
  if ( destination_field->opcode == EXPR_INDIRECTION && header_is_bit_field((unsigned char *)field_view) )
  {
    source_field = destination_field;
  }
  else
  {
    field_view = &assigned_value->type_header;
    if ( assigned_value->opcode != EXPR_CONVERT )
      return 0;
    source_field = (SdsExpression *)assigned_value->value_or_left;
    field_view = &source_field->type_header;
    if ( source_field->opcode != EXPR_INDIRECTION || !header_is_bit_field((unsigned char *)field_view) )
      return 0;
  }
  field_bits = backend_type_size_bytes(field_view);
  container_kind = bit_field_kind_code(field_view);
  container_bits = 8 * ccm_type_widths[container_kind & CCM1Q_TYPE_BASE_MASK];
  field_shift = container_bits - (field_bits + bit_field_mode_offset(ccm_header_mode_word(field_view)));
  field_view->kind_qualifiers = container_kind;
  if ( destination_field == source_field )
  {
    target_type.kind_qualifiers = container_kind;
    target_type.derivation_count = 0;
    field_mask = low_bit_masks[field_bits];
    needs_clear = 1;
    if ( expression_is_literal(assigned_value) )
      needs_clear = (field_mask & (int)assigned_value->value_or_left) != field_mask;
    mask_constant = (SdsTypeHeader *)make_typed_constant(field_mask, &target_type);
    masked_value = make_bitwise_expression(EXPR_BITWISE_AND, &assigned_value->type_header, mask_constant);
    assigned_value = backend_convert_expression_type(masked_value, &target_type);
    if ( !expression_is_literal(assigned_value) )
    {
      if ( field_shift )
      {
        shift_count = (SdsExpression *)make_int_constant(field_shift);
        shift_count_converted = backend_convert_expression_type(shift_count, &shift_count_type);
        assigned_value = (SdsExpression *)make_node(EXPR_SHIFT_LEFT, (int)assigned_value, (int)shift_count_converted, (int)&target_type);
      }
    }
    else
    {
      shift_constant = (SdsTypeHeader *)make_int_constant(field_shift);
      shifted_constant = (SdsExpression *)make_shift_expression(EXPR_SHIFT_LEFT, &assigned_value->type_header, shift_constant);
      assigned_value = backend_convert_expression_type(shifted_constant, &target_type);
    }
    if ( needs_clear )
    {
      clear_mask_constant = (SdsExpression *)make_typed_constant(~(field_mask << field_shift), &target_type);
      clear_mask = backend_convert_expression_type(clear_mask_constant, &target_type);
      destination_field = (SdsExpression *)make_node(EXPR_AND_ASSIGN,
              (int)destination_field, (int)clear_mask, (int)&target_type);
    }
    assignment->value_or_left = (unsigned int)destination_field;
    assignment->high_word_or_right = (unsigned int)assigned_value;
    crunch((ccm1q_expression_view *)assigned_value, 0, 0, 0, 0, 0);
    crunch((ccm1q_expression_view *)destination_field, 0, 16, 0, 0, 0);
    merged_assignment = make_assignment(EXPR_OR_ASSIGN, destination_field, assigned_value);
    target_type = assignment->type_header;
    *assignment = *merged_assignment;
    crunch((ccm1q_expression_view *)assign_node, 0, 16, 0, 0, 0);
    assignment->type_header = target_type;
  }
  else
  {
    target_type.kind_qualifiers = container_kind;
    target_type.derivation_count = 0;
    if ( field_shift )
    {
      extract_shift_count = (SdsExpression *)make_int_constant(field_shift);
      extract_shift_converted = backend_convert_expression_type(extract_shift_count, &shift_count_type);
      source_field = (SdsExpression *)make_node(EXPR_SHIFT_RIGHT, (int)source_field, (int)extract_shift_converted, (int)&target_type);
    }
    target_type = source_field->type_header;
    field_width_constant = make_int_constant(field_bits);
    extract_node = (SdsExpression *)make_node(EXPR_BIT_FIELD_EXTRACT, (int)source_field, field_width_constant, (int)&target_type);
    assigned_value->value_or_left = (unsigned int)extract_node;
    crunch((ccm1q_expression_view *)assign_node, 0, 16, 0, 0, 0);
  }
  return 1;
}
