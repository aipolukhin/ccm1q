#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl header_is_bit_field(unsigned char *);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int low_bit_masks[34];
extern int __cdecl make_typed_constant(int, unsigned int *);
extern SdsExpression *__cdecl make_bitwise_expression(int opcode, SdsTypeHeader *type_header, SdsTypeHeader *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl make_int_constant(int);
extern SdsTypeHeader shift_count_type;
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_shift_expression(int, SdsTypeHeader *type_header, SdsTypeHeader *);
extern int __cdecl crunch(ccm1q_expression_view *node, SdsInstructionRule *rule, int, int *, int, int *);
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *node);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
int __cdecl assign_bit_field(int assign_node);

int __cdecl assign_bit_field(int assign_node)
{
  int kind_code;
  int container_bits;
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
  SdsTypeHeader *destination_field;
  SdsExpression *merged_assignment;
  SdsTypeHeader *source_field;
  SdsExpression *extract_node;
  SdsTypeHeader target_type;
  int container_kind;
  SdsTypeHeader *node_view;
  int field_shift;
  int needs_clear;
  int assign_opcode;
  SdsExpression *assigned_value;
  int field_mask;
  SdsTypeHeader *field_view;

  node_view = (SdsTypeHeader *)assign_node;
  assign_opcode = (char)((const SdsExpression *)assign_node)->opcode;
  if ( assign_opcode != EXPR_ASSIGN || !ccm_header_is_integer(node_view) && !header_is_pointer(node_view) )
    return 0;
  destination_field = (SdsTypeHeader *)node_view[3].derivation_table;
  assigned_value = *(SdsExpression **)&node_view[4].kind_qualifiers;
  field_view = destination_field;
  if ( CCM1Q_LOW_U8(destination_field[1].derivation_index) == 19 && header_is_bit_field(field_view) )
  {
    source_field = destination_field;
  }
  else
  {
    field_view = &assigned_value->type_header;
    if ( assigned_value->opcode != EXPR_CONVERT )
      return 0;
    source_field = (SdsTypeHeader *)field_view[3].derivation_table;
    field_view = source_field;
    if ( CCM1Q_LOW_U8(source_field[1].derivation_index) != 19 || !header_is_bit_field(field_view) )
      return 0;
  }
  field_bits = backend_type_size_bytes(field_view);
  CCM1Q_LOW_U8(kind_code) = bit_field_kind_code(field_view);
  container_kind = kind_code;
  container_bits = 8 * ccm_type_widths[kind_code & 0xF];
  field_shift = container_bits - (field_bits + (unsigned char)(ccm_header_mode_word(field_view) >> 16));
  field_view->kind_qualifiers = container_kind;
  if ( destination_field == source_field )
  {
    target_type.kind_qualifiers = container_kind;
    target_type.derivation_count = 0;
    field_mask = low_bit_masks[field_bits];
    needs_clear = 1;
    node_view = &assigned_value->type_header;
    if ( assigned_value->opcode == EXPR_CONSTANT && (*(unsigned short *)&node_view[1].kind_qualifiers & 8) == 0 )
      needs_clear = (field_mask & (int)node_view[3].derivation_table) != field_mask;
    mask_constant = (SdsTypeHeader *)make_typed_constant(field_mask, &target_type);
    masked_value = make_bitwise_expression(EXPR_BITWISE_AND, &assigned_value->type_header, mask_constant);
    assigned_value = backend_convert_expression_type(masked_value, &target_type);
    node_view = &assigned_value->type_header;
    if ( assigned_value->opcode != EXPR_CONSTANT || (*(unsigned short *)&node_view[1].kind_qualifiers & 8) != 0 )
    {
      if ( field_shift )
      {
        shift_count = (SdsExpression *)make_int_constant(field_shift);
        shift_count_converted = backend_convert_expression_type(shift_count, &shift_count_type);
        assigned_value = make_node(EXPR_SHIFT_LEFT, (unsigned int)assigned_value, (unsigned int)shift_count_converted, &target_type);
      }
    }
    else
    {
      shift_constant = (SdsTypeHeader *)make_int_constant(field_shift);
      shifted_constant = make_shift_expression(EXPR_SHIFT_LEFT, &assigned_value->type_header, shift_constant);
      assigned_value = backend_convert_expression_type(shifted_constant, &target_type);
    }
    if ( needs_clear )
    {
      clear_mask_constant = (SdsExpression *)make_typed_constant(~(field_mask << field_shift), &target_type);
      clear_mask = backend_convert_expression_type(clear_mask_constant, &target_type);
      destination_field = (SdsTypeHeader *)make_node(
                                                     EXPR_AND_ASSIGN,
                                                     (unsigned int)destination_field,
                                                     (unsigned int)clear_mask,
                                                     &target_type);
    }
    node_view = (SdsTypeHeader *)assign_node;
    *(unsigned int *)(assign_node + 28) = destination_field;
    *(unsigned int *)&node_view[4].kind_qualifiers = assigned_value;
    crunch((ccm1q_expression_view *)assigned_value, 0, 0, 0, 0, 0);
    crunch((ccm1q_expression_view *)destination_field, 0, 16, 0, 0, 0);
    merged_assignment = make_assignment(EXPR_OR_ASSIGN, destination_field, assigned_value);
    copy_words8(&target_type, (unsigned int *)assign_node);
    node_view = (SdsTypeHeader *)assign_node;
    copy_words48((ccm1q_expression_view *)assign_node, (const ccm1q_expression_view *)merged_assignment);
    crunch((ccm1q_expression_view *)assign_node, 0, 16, 0, 0, 0);
    copy_words8((unsigned int *)assign_node, &target_type);
  }
  else
  {
    target_type.kind_qualifiers = container_kind;
    target_type.derivation_count = 0;
    if ( field_shift )
    {
      extract_shift_count = (SdsExpression *)make_int_constant(field_shift);
      extract_shift_converted = backend_convert_expression_type(extract_shift_count, &shift_count_type);
      source_field = (SdsTypeHeader *)make_node(EXPR_SHIFT_RIGHT, (unsigned int)source_field, (unsigned int)extract_shift_converted, &target_type);
    }
    copy_words8(&target_type, source_field);
    field_width_constant = make_int_constant(field_bits);
    extract_node = make_node(EXPR_BIT_FIELD_EXTRACT, (unsigned int)source_field, field_width_constant, &target_type);
    assigned_value->value_or_left = (unsigned int)extract_node;
    crunch((ccm1q_expression_view *)assign_node, 0, 16, 0, 0, 0);
  }
  return 1;
}
