#include "compiler_abi.h"
#include "host_scalar_types.h"
#include "float_arithmetic.h"
#include "driver_diagnostics.h"
#include "type_queries.h"
#include "options_file.h"
#include "expression_operands.h"
#include "symbol_kinds.h"

extern char str_incompatible_type_right_side_i[];
extern char str_invalid_left_side_for_assignment[];
SdsExpression *cxx_find_indirection_operand(const SdsExpression *);
int cxx_is_class_conditional(const SdsExpression *);
extern char str_no_conversion_to_enumeration_typ[];
SdsExpression *cxx_member_address(SdsExpression *);
SdsExpression *convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int);
SdsExpression *cxx_assign_member_pointer(SdsExpression *target, SdsExpression *value, SdsTypeHeader *target_type);
int cxx_type_needs_destruction(SdsTypeHeader *);
int cxx_is_class_temporary(const SdsExpression *);
extern char backend_normalized_opcodes[];
extern char shift_assignments_normalized;
int arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
SdsTypeHeader *integer_type_like(SdsTypeHeader *type_header, int signed_requested);
void normalize_constant(SdsExpression *node);
extern char str_invalid_type_for[];
extern char str_op_assign_add[];
extern char str_op_assign_sub[];
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsExpression *make_multiplication_expression(SdsExpression *, SdsExpression *);
extern char no_pointer_scaling;
extern char str_op_assign_mod[];
extern char str_op_assign_mul[];
extern char str_op_assign_div[];
extern char str_cannot_divide_by_zero[];
extern char str_op_assign_lshift[];
extern char str_op_assign_rshift[];
extern SdsTypeHeader shift_count_type;
extern char str_op_assign_or[];
extern char str_op_assign_xor[];
extern char str_op_assign_and[];
extern int low_bit_masks[34];
extern char str_bassign[];
static int ordinary_constant(const SdsExpression *value)
{
  return value->opcode == EXPR_CONSTANT && !(value->flags & EXPR_STACK_OFFSET);
}

/* Assign a class-valued call directly when the temporary has no destructor. */
static SdsExpression *omit_copy_of_call_result(SdsExpression *value)
{
  SdsExpression *temporary;
  SdsExpression *call;
  SdsExpression *address;

  if (value->opcode != EXPR_ASSIGN || !cxx_is_class_temporary(value))
    return value;
  temporary = value->left_operand;
  call = value->right_operand;
  if (!(backend_opcode_class_flags[(signed char)call->opcode] & EXPR_CLASS_CALL) ||
      temporary->opcode != EXPR_INDIRECTION ||
      !is_struct_or_union_type(&temporary->type_header) ||
      cxx_type_needs_destruction(&temporary->type_header))
    return value;
  address = temporary->left_operand;
  if (address->opcode != EXPR_VARIABLE || !(address->symbol->flags & SDS_SYMBOL_TEMPORARY))
    return value;

  call->type_header = value->type_header;
  return call;
}

static SdsExpression *build_plain_assignment(SdsExpression *target, SdsExpression *value,
                                             SdsTypeHeader *type)
{
  SdsExpression *first;
  SdsExpression *second;
  SdsExpression *combined;
  int opcode;
  int replacement;

  value = convert_for_assignment(type, value, 0);
  if (!value)
    return make_int_constant(0);
  if (compiler_options.dialect) {
    if (derivation_has_kind16(type))
      return cxx_assign_member_pointer(target, value, type);
    value = omit_copy_of_call_result(value);
  }

  opcode = (signed char)value->opcode;
  first = value->left_operand;
  second = value->right_operand;
  if (has_side_effects(target))
    return make_binary_node(EXPR_ASSIGN, target, value, type);
  replacement = backend_normalized_opcodes[opcode];
  if (!replacement)
    return make_binary_node(EXPR_ASSIGN, target, value, type);

  switch (opcode) {
  case EXPR_NEGATE:
  case EXPR_COMPLEMENT:
    if (!same_expression(target, first))
      break;
    combined = make_unary_node(replacement, first, &first->type_header);
    return backend_convert_expression_type(combined, type);
  case EXPR_SHIFT_RIGHT:
  case EXPR_SHIFT_LEFT:
    if (!shift_assignments_normalized)
      break;
    /* fall through */
  case EXPR_ADD:
  case EXPR_SUBTRACT:
  case EXPR_MULTIPLY:
  case EXPR_DIVIDE:
  case EXPR_REMAINDER:
  case EXPR_BITWISE_AND:
  case EXPR_BITWISE_XOR:
  case EXPR_BITWISE_OR:
    if (same_expression(target, first)) {
      combined = make_binary_node(replacement, first, second, &first->type_header);
      return backend_convert_expression_type(combined, type);
    }
    if ((opcode == EXPR_ADD || opcode == EXPR_MULTIPLY || opcode == EXPR_BITWISE_AND ||
         opcode == EXPR_BITWISE_XOR || opcode == EXPR_BITWISE_OR) && same_expression(target, second)) {
      combined = make_binary_node(replacement, second, first, &second->type_header);
      return backend_convert_expression_type(combined, type);
    }
    break;
  default:
    break;
  }
  return make_binary_node(EXPR_ASSIGN, target, value, type);
}

static SdsExpression *build_pointer_assignment(int opcode, SdsExpression *target, SdsExpression *value,
                                               SdsTypeHeader *target_type, SdsTypeHeader *value_type)
{
  SdsTypeHeader *integer_type;
  SdsTypeHeader element_type;
  int zero_offset = 0;
  SdsExpression *extent;
  SdsExpression *byte_offset;

  if (!header_is_pointer(target_type)) {
    report_error_with_text(str_invalid_type_for, opcode == EXPR_ADD_ASSIGN ? str_op_assign_add : str_op_assign_sub);
    return make_int_constant(0);
  }
  integer_type = integer_type_like(target_type, 1);
  if (header_is_byte_pointer(target_type)) {
    zero_offset = ordinary_constant(value) && !value->constant_word;
    if (!zero_offset) {
      value->type_header = *integer_type;
      normalize_constant(value);
    }
    target->type_header = *value_type;
    return zero_offset ? target : make_binary_node(opcode, target, value, value_type);
  }
  if (!ccm_header_is_integer(value_type)) {
    report_error_with_text(str_invalid_type_for, opcode == EXPR_ADD_ASSIGN ? str_op_assign_add : str_op_assign_sub);
    return make_int_constant(0);
  }
  if (ordinary_constant(value) && !value->constant_word)
    return target;

  ccm_header_base_step(target_type, &element_type);
  if (!no_pointer_scaling) {
    extent = make_typed_constant(backend_type_size_bytes(&element_type), integer_type);
    byte_offset = make_multiplication_expression(value, extent);
    value = backend_convert_expression_type(byte_offset, integer_type);
  }
  return make_binary_node(opcode, target, value, target_type);
}

static SdsExpression *build_additive_assignment(int opcode, SdsExpression *target, SdsExpression *value,
                                               SdsTypeHeader *target_type, SdsTypeHeader *value_type)
{
  SdsTypeHeader common_type;

  common_type.kind_qualifiers = arithmetic_conversion_code(target_type, value_type);
  if (!common_type.kind_qualifiers)
    return build_pointer_assignment(opcode, target, value, target_type, value_type);

  common_type.derivation_count = 0;
  value = backend_convert_expression_type(value, &common_type);
  if (ordinary_constant(value)) {
    if (ccm_header_is_integer(&common_type)) {
      if (!value->constant_word)
        return target;
    } else if (!float_words_nonzero(value->constant_words)) {
      return target;
    }
  }
  if (ccm_header_is_integer(&common_type))
    value = backend_convert_expression_type(value, target_type);
  return make_binary_node(opcode, target, value, target_type);
}

static int can_copy_multiplicative_target(SdsExpression *target)
{
  int opcode = (signed char)target->opcode;

  if (has_side_effects(target))
    return 0;
  if (opcode == EXPR_INDIRECTION)
    opcode = (signed char)target->left_operand->opcode;
  return (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0;
}

static SdsExpression *fold_integer_product_assignment(int opcode, SdsExpression *target, SdsExpression *value,
                                                      SdsTypeHeader *target_type, SdsTypeHeader *common_type)
{
  const SdsPowerOfTwo *power;
  SdsExpression *target_value;
  SdsExpression *product;
  SdsExpression *target_copy;
  SdsExpression *shift;

  if (opcode == EXPR_MULTIPLY_ASSIGN && can_copy_multiplicative_target(target)) {
    target_value = copy_expression_tree(target);
    product = make_multiplication_expression(target_value, value);
    target_copy = copy_expression_tree(target);
    return make_assignment(EXPR_ASSIGN, target_copy, product);
  }
  if ((opcode == EXPR_MULTIPLY_ASSIGN && target->opcode == EXPR_INDIRECTION) ||
      (opcode != EXPR_MULTIPLY_ASSIGN && (target_type->kind_qualifiers & CCM1Q_TYPE_UNSIGNED))) {
    power = power_of_two(value->constant_word);
    if (!power->out_of_range && !power->inexact) {
      if (opcode == EXPR_REMAINDER_ASSIGN)
        return make_assignment(EXPR_AND_ASSIGN, target, make_typed_constant(power->value - 1, common_type));
      shift = make_int_constant(power->exponent);
      return make_assignment(opcode == EXPR_MULTIPLY_ASSIGN ? EXPR_SHIFT_LEFT_ASSIGN : EXPR_SHIFT_RIGHT_ASSIGN,
                             target, shift);
    }
  }
  return make_binary_node(opcode, target, value, target_type);
}

static SdsExpression *build_product_assignment(int opcode, SdsExpression *target, SdsExpression *value,
                                               SdsTypeHeader *target_type, SdsTypeHeader *value_type)
{
  SdsTypeHeader common_type;
  int value_size;

  if (opcode == EXPR_REMAINDER_ASSIGN && (!ccm_header_is_integer(target_type) || !ccm_header_is_integer(value_type))) {
    report_error_with_text(str_invalid_type_for, str_op_assign_mod);
    return make_int_constant(0);
  }

  common_type.kind_qualifiers = arithmetic_conversion_code(target_type, value_type);
  if (!common_type.kind_qualifiers) {
    report_error_with_text(str_invalid_type_for, opcode == EXPR_MULTIPLY_ASSIGN ? str_op_assign_mul : str_op_assign_div);
    return make_int_constant(0);
  }
  common_type.derivation_count = 0;
  if (opcode == EXPR_MULTIPLY_ASSIGN && ccm_header_is_integer(&common_type)) {
    value = backend_convert_expression_type(value, target_type);
  } else if (((target_type->kind_qualifiers ^ value_type->kind_qualifiers) & CCM1Q_TYPE_UNSIGNED) ||
             !ccm_header_is_integer(&common_type)) {
    value = backend_convert_expression_type(value, &common_type);
  } else {
    value_size = backend_type_size_bytes(value_type);
    value = backend_convert_expression_type(value, value_size <= backend_type_size_bytes(target_type)
                                           ? target_type : value_type);
  }

  if (!ordinary_constant(value))
    return make_binary_node(opcode, target, value, target_type);
  if (ccm_header_is_integer(&common_type)) {
    if (value->constant_word > 1)
      return fold_integer_product_assignment(opcode, target, value, target_type, &common_type);
    if (value->constant_word == 1) {
      if (opcode != EXPR_REMAINDER_ASSIGN)
        return target;
      return make_assignment(EXPR_ASSIGN, target, make_int_constant(0));
    }
  } else if (float_words_nonzero(value->constant_words)) {
    return make_binary_node(opcode, target, value, target_type);
  }
  if (opcode == EXPR_MULTIPLY_ASSIGN)
    return make_assignment(EXPR_ASSIGN, target, make_int_constant(0));
  ccm_raw_template_message(str_cannot_divide_by_zero);
  return make_int_constant(0);
}

static SdsExpression *build_bitwise_assignment(int opcode, SdsExpression *target, SdsExpression *value,
                                               SdsTypeHeader *target_type, SdsTypeHeader *value_type)
{
  int target_width;
  unsigned int mask;
  const char *operator_text;

  if (!ccm_header_is_integer(target_type) || !ccm_header_is_integer(value_type)) {
    operator_text = opcode == EXPR_OR_ASSIGN ? str_op_assign_or
                  : opcode == EXPR_XOR_ASSIGN ? str_op_assign_xor : str_op_assign_and;
    report_error_with_text(str_invalid_type_for, operator_text);
    return make_int_constant(0);
  }

  value = backend_convert_expression_type(value, target_type);
  if (ordinary_constant(value)) {
    if (!value->constant_word) {
      if (opcode == EXPR_AND_ASSIGN)
        return make_assignment(EXPR_ASSIGN, target, value);
      return target;
    }
    if (opcode == EXPR_AND_ASSIGN) {
      target_width = backend_type_size_bytes(target_type);
      if (!header_is_bit_field(target_type))
        target_width *= 8;
      mask = low_bit_masks[target_width];
      if ((value->constant_word & mask) == mask)
        return target;
    }
  }
  return make_binary_node(opcode, target, value, target_type);
}


SdsExpression *make_assignment(int opcode, SdsExpression *target, SdsExpression *value)
{
  SdsTypeHeader target_type;
  SdsTypeHeader value_type;

  target = decay_operand(target);
  value = decay_operand(value);
  target_type = target->type_header;
  value_type = value->type_header;
  if (header_is_void(&value_type)) {
    ccm_raw_template_message(str_incompatible_type_right_side_i);
    return make_int_constant(0);
  }
  if (target->opcode != EXPR_INDIRECTION && target->opcode != EXPR_REGISTER &&
      (!compiler_options.dialect || (!cxx_find_indirection_operand(target) && !cxx_is_class_conditional(target)))) {
    ccm_raw_template_message(str_invalid_left_side_for_assignment);
    return make_int_constant(0);
  }

  if (compiler_options.dialect && opcode != EXPR_ASSIGN && type_base_code(&target_type) == CCM1Q_TYPE_KIND_ENUM)
    ccm_raw_template_message(str_no_conversion_to_enumeration_typ);
  if (target->opcode == EXPR_CONDITIONAL || target->opcode == EXPR_CONDITIONAL_EFFECTS)
    target = make_indirection(cxx_member_address(target));

  switch (opcode) {
  case EXPR_ASSIGN:
    return build_plain_assignment(target, value, &target_type);
  case EXPR_ADD_ASSIGN:
  case EXPR_SUBTRACT_ASSIGN:
    return build_additive_assignment(opcode, target, value, &target_type, &value_type);
  case EXPR_MULTIPLY_ASSIGN:
  case EXPR_DIVIDE_ASSIGN:
  case EXPR_REMAINDER_ASSIGN:
    return build_product_assignment(opcode, target, value, &target_type, &value_type);
  case EXPR_SHIFT_RIGHT_ASSIGN:
  case EXPR_SHIFT_LEFT_ASSIGN:
    if (!ccm_header_is_integer(&target_type) || !ccm_header_is_integer(&value_type)) {
      report_error_with_text(str_invalid_type_for,
                             opcode == EXPR_SHIFT_LEFT_ASSIGN ? str_op_assign_lshift : str_op_assign_rshift);
      return make_int_constant(0);
    }
    value = backend_convert_expression_type(value, &shift_count_type);
    if (ordinary_constant(value) && !value->constant_word)
      return target;
    return make_binary_node(opcode, target, value, &target_type);
  case EXPR_AND_ASSIGN:
  case EXPR_XOR_ASSIGN:
  case EXPR_OR_ASSIGN:
    return build_bitwise_assignment(opcode, target, value, &target_type, &value_type);
  default:
    report_internal_error(str_bassign);
  }
}
