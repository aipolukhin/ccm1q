/* Convert an expression to the requested type, folding constant casts in place. */
#include "compiler_abi.h"
#include "expression_operands.h"
#include "type_queries.h"
#include "record_copy.h"
#include "options_file.h"
#include "compiler_operators.h"

extern char address_conversion;
int derivation_has_kind8(SdsTypeHeader *type_header);
int derivation_has_kind16(SdsTypeHeader *type_header);
int derivation_kind_at(SdsTypeHeader *type_header, int index);
char report_warning_with_text(char *format, int text);
char report_error_with_two_texts(char *format, int first_text, int second_text);
int ccm_raw_template_message(char *message);
void cxx_check_member_function_address(SdsExpression *node, int mode, int context);
unsigned char bit_field_kind_code(SdsTypeHeader *type_header);
int types_compatible(SdsTypeHeader *first, SdsTypeHeader *second);
int backend_type_class(SdsTypeHeader *type_header);
unsigned int fold_constant_to_pointer_class(unsigned int *constant_word, int target_type_class);
int cxx_convert_class_pointer(SdsExpression **node, SdsTypeHeader *target_type);
SdsTypeHeader *integer_type_like(SdsTypeHeader *type_header, int signed_requested);
int integer_to_double(unsigned int *destination, int integer, int signed_value);
void round_node_float_constant(SdsExpression *node);
int enum_kind_code(SdsTypeHeader *type_header);
unsigned int double_to_integer(unsigned int *destination, const unsigned int *words);
void normalize_constant(SdsExpression *node);
unsigned int fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
int register_class_fits(SdsTypeHeader *type_header, SdsExpression *node);
SdsExpression *make_binary_folded(int opcode, SdsExpression *first, SdsExpression *second);
int low_part_offset(SdsTypeHeader *narrow_type, SdsTypeHeader *wide_type);
SdsExpression *make_addition_expression(SdsExpression *first, SdsExpression *second);
int backend_type_size_bytes(SdsTypeHeader *type_header);
int integer_kind_code(SdsTypeHeader *type_header);
unsigned int fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size);
int cxx_convert_class_value(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsExpression **node);

extern SdsTypeHeader unsigned_long_type_header;
extern SdsTypeHeader long_type_header;
extern short ccm_type_widths[];
extern const char *base_type_names[];
extern char str_empty_conversion_warning;
extern char str_cannot_cast[];
extern char cast_word_to[];
extern char cast_word_from[];
extern char str_array_3[];
extern char str_function_5[];
extern char str_array[];
extern char str_function_3[];
extern char str_cannot_convert_between_floats_an[];

static SdsExpression *convert_conditional_values(SdsExpression *node, SdsTypeHeader *target_type,
                                                 char saved_address_conversion)
{
  SdsExpression *then_value = node->right_operand;
  SdsExpression *else_value = node->third_operand;

  if (then_value)
  {
    address_conversion = saved_address_conversion;
    then_value = backend_convert_expression_type(then_value, target_type);
  }
  if (else_value)
  {
    address_conversion = saved_address_conversion;
    else_value = backend_convert_expression_type(node->third_operand, target_type);
  }

  node->right_operand = then_value;
  node->third_operand = else_value;
  node->type_header = (then_value ? then_value : else_value)->type_header;
  return node;
}

static SdsExpression *convert_or_retype(SdsExpression *node, SdsTypeHeader *target_type)
{
  if (!types_compatible(target_type, &node->type_header))
    return make_unary_node(EXPR_CONVERT, node, target_type);
  node->type_header = *target_type;
  return node;
}

static void check_function_pointer_cast(SdsExpression *node, SdsTypeHeader *target_type)
{
  SdsExpression *value = node;
  SdsTypeHeader *source_type;
  char *warning;

  while (value->opcode == EXPR_COMMA)
    value = value->right_operand;
  source_type = &value->type_header;
  if ((value->opcode != EXPR_CONSTANT ||
       (!ccm_header_is_integer(source_type) && !header_is_pointer(source_type))) &&
      function_pointer_conversion_check(source_type, target_type, &warning) == 3)
    report_warning_with_text(warning, (int)&str_empty_conversion_warning);

  source_type = &node->type_header;
  if (compiler_options.dialect &&
      (node->opcode == EXPR_SYMBOL || node->opcode == EXPR_PC_RELATIVE_SYMBOL) &&
      (header_is_pointer(source_type) || derivation_has_kind16(source_type)) &&
      derivation_kind_at(source_type, 1) == SDS_DERIVATION_FUNCTION)
    cxx_check_member_function_address(node, 0, -1);
}

static SdsExpression *invalid_float_pointer_cast(SdsTypeHeader *target_type)
{
  ccm_raw_template_message(str_cannot_convert_between_floats_an);
  return backend_convert_expression_type(make_int_constant(0), target_type);
}

static void remember_address_type(SdsExpression *node, char saved_address_conversion)
{
  if (saved_address_conversion)
  {
    node->flags |= EXPR_SAVED_ADDRESS_CONVERSION;
    node->saved_type_class = backend_type_class(&node->type_header);
  }
}

static SdsExpression *convert_to_pointer(SdsExpression *node, SdsTypeHeader *target_type,
                                        int source_base, char saved_address_conversion)
{
  if ((derivation_has_kind8(target_type) || derivation_has_kind16(target_type)) &&
      cxx_convert_class_pointer(&node, target_type))
    return node;

  switch (source_base)
  {
    case CCM1Q_TYPE_KIND_CHAR:
    case CCM1Q_TYPE_KIND_SHORT:
    case CCM1Q_TYPE_KIND_INT:
    case CCM1Q_TYPE_KIND_LONG:
    case CCM1Q_TYPE_KIND_ENUM:
      remember_address_type(node, saved_address_conversion);
      if (!expression_is_literal(node))
        return convert_or_retype(node, target_type);
      fold_constant_to_pointer_class(&node->constant_word, backend_type_class(target_type));
      node->type_header = *target_type;
      return node;

    case CCM1Q_TYPE_KIND_FLOAT:
    case CCM1Q_TYPE_KIND_DOUBLE:
    case CCM1Q_TYPE_KIND_LONG_DOUBLE:
      return invalid_float_pointer_cast(target_type);

    case SDS_BASE_CODE_INDIRECT:
      if (compiler_options.dialect && cxx_convert_class_pointer(&node, target_type))
        return node;
      {
        int source_class = backend_type_class(&node->type_header);
        if (source_class != backend_type_class(target_type))
        {
          SdsTypeHeader *integer_type = integer_type_like(&node->type_header, 0);
          SdsExpression *integer = backend_convert_expression_type(node, integer_type);
          return backend_convert_expression_type(integer, target_type);
        }
      }
      break;
  }
  return convert_or_retype(node, target_type);
}

static SdsExpression *convert_to_float(SdsExpression *node, SdsTypeHeader *target_type,
                                      int source_base, int target_base)
{
  if (!expression_is_literal(node))
    return convert_or_retype(node, target_type);

  switch (source_base)
  {
    case CCM1Q_TYPE_KIND_CHAR:
    case CCM1Q_TYPE_KIND_SHORT:
    case CCM1Q_TYPE_KIND_INT:
    case CCM1Q_TYPE_KIND_ENUM:
      node = backend_convert_expression_type(
          node, (node->type_header.kind_qualifiers & CCM1Q_TYPE_UNSIGNED)
                ? &unsigned_long_type_header : &long_type_header);
      /* Fall through once the integer occupies a full word. */
    case CCM1Q_TYPE_KIND_LONG:
      {
        unsigned int words[2];
        integer_to_double(words, (int)node->constant_word,
                          !(node->type_header.kind_qualifiers & CCM1Q_TYPE_UNSIGNED));
        node->constant_word = words[0];
        node->constant_high_word = words[1];
      }
      /* Fall through to the rounding for the requested width. */
    case CCM1Q_TYPE_KIND_FLOAT:
    case CCM1Q_TYPE_KIND_DOUBLE:
    case CCM1Q_TYPE_KIND_LONG_DOUBLE:
      if (ccm_type_widths[target_base] == 4)
        round_node_float_constant(node);
      break;

    case SDS_BASE_CODE_INDIRECT:
      return invalid_float_pointer_cast(target_type);
  }

  node->type_header = *target_type;
  return node;
}

static SdsTypeHeader narrow_integer_type(const SdsTypeHeader *target_type, int target_base)
{
  SdsTypeHeader type = {
    .kind_qualifiers = (unsigned char)(target_base | (target_type->kind_qualifiers & CCM1Q_TYPE_UNSIGNED))
  };

  return type;
}

static void narrow_integer_operands(SdsExpression *node, SdsTypeHeader *target_type, int target_base)
{
  SdsTypeHeader narrow_type = narrow_integer_type(target_type, target_base);
  SdsExpression *left = backend_convert_expression_type(node->left_operand, &narrow_type);

  node->left_operand = left;
  if ((backend_opcode_class_flags[(signed char)node->opcode] & EXPR_CLASS_BINARY) &&
      node->opcode != EXPR_SHIFT_LEFT)
  {
    int opcode = (signed char)node->opcode;
    SdsExpression *right = backend_convert_expression_type(node->right_operand, &narrow_type);

    copy_expression_record(node, make_binary_folded(opcode, left, right));
  }
  node->type_header = narrow_type;
}

static SdsExpression *narrow_indirection(SdsExpression *node, SdsTypeHeader *target_type)
{
  int offset = low_part_offset(target_type, &node->type_header);
  SdsTypeHeader address_type;
  SdsExpression *displacement;

  if (offset < 0)
    return convert_or_retype(node, target_type);
  address_type = node->left_operand->type_header;
  displacement = make_typed_constant(offset, &address_type);
  address_type.kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
  address_type.derivation_count = 1;
  address_type.derivation_index = -4;
  node->left_operand->type_header = address_type;

  node->left_operand = make_addition_expression(node->left_operand, displacement);
  node->type_header = *target_type;
  return node;
}

static SdsExpression *shorten_integer_conversion(SdsExpression *node, SdsTypeHeader *target_type,
                                                 int target_size)
{
  SdsExpression *operand = node->left_operand;
  SdsTypeHeader source_type = operand->type_header;

  if (!ccm_header_is_integer(&source_type) || header_is_bit_field(&source_type))
    return node;
  if (backend_type_size_bytes(&source_type) >= target_size)
    return operand;

  node->type_header.kind_qualifiers &= (unsigned char)~CCM1Q_TYPE_BASE_MASK;
  node->type_header.kind_qualifiers |= integer_kind_code(target_type) & CCM1Q_TYPE_BASE_MASK;
  return node;
}

static SdsExpression *convert_integer_operand(SdsExpression *node, SdsTypeHeader *target_type,
                                              int source_base, int target_base, int target_size,
                                              int target_signed)
{
  switch (node->opcode)
  {
    case EXPR_CONSTANT:
      if (expression_is_literal(node))
      {
        node->constant_word = fold_to_width(node->constant_word, 8 * target_size, target_signed);
        node->type_header = *target_type;
        return node;
      }
      break;

    case EXPR_REGISTER:
      if (register_class_fits(target_type, node))
      {
        node->type_header = *target_type;
        return node;
      }
      break;

    case EXPR_NEGATE:
    case EXPR_COMPLEMENT:
    case EXPR_ADD:
    case EXPR_MULTIPLY:
    case EXPR_SHIFT_LEFT:
    case EXPR_BITWISE_AND:
    case EXPR_BITWISE_XOR:
    case EXPR_BITWISE_OR:
      if (ccm_type_widths[source_base] > target_size)
        narrow_integer_operands(node, target_type, target_base);
      break;

    case EXPR_INDIRECTION:
      return narrow_indirection(node, target_type);

    case EXPR_CONVERT:
      if (ccm_type_widths[source_base] > target_size)
        node = shorten_integer_conversion(node, target_type, target_size);
      break;

    case EXPR_MULTIPLY_BYTES:
    case EXPR_MULTIPLY_WORDS:
      if (backend_type_size_bytes(&node->left_operand->type_header) == target_size)
      {
        node->opcode = EXPR_MULTIPLY;
        node->type_header = narrow_integer_type(target_type, target_base);
      }
      break;
  }

  return convert_or_retype(node, target_type);
}

static SdsExpression *convert_to_integer(SdsExpression *node, SdsTypeHeader *target_type,
                                         int source_base, int target_base, int target_signed,
                                         char saved_address_conversion)
{
  int target_size;

  if (target_base == CCM1Q_TYPE_KIND_ENUM)
    target_base = enum_kind_code(target_type) & CCM1Q_TYPE_BASE_MASK;
  target_size = ccm_type_widths[target_base];

  switch (source_base)
  {
    case CCM1Q_TYPE_KIND_CHAR:
    case CCM1Q_TYPE_KIND_SHORT:
    case CCM1Q_TYPE_KIND_INT:
    case CCM1Q_TYPE_KIND_LONG:
      break;

    case CCM1Q_TYPE_KIND_FLOAT:
    case CCM1Q_TYPE_KIND_DOUBLE:
    case CCM1Q_TYPE_KIND_LONG_DOUBLE:
      if (!expression_is_literal(node))
        return convert_or_retype(node, target_type);
      {
        const unsigned int words[2] = {node->constant_word, node->constant_high_word};
        unsigned int integer;
        double_to_integer(&integer, words);
        node->constant_word = integer;
        node->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_LONG;
        node->type_header.derivation_count = 0;
        normalize_constant(node);
        source_base = CCM1Q_TYPE_KIND_LONG;
      }
      break;

    case CCM1Q_TYPE_KIND_ENUM:
      source_base = enum_kind_code(&node->type_header) & CCM1Q_TYPE_BASE_MASK;
      break;

    case SDS_BASE_CODE_INDIRECT:
      remember_address_type(node, saved_address_conversion);
      if (!expression_is_literal(node))
        return convert_or_retype(node, target_type);
      fold_pointer_constant(&node->constant_word, backend_type_class(&node->type_header), target_size);
      node->type_header = *target_type;
      normalize_constant(node);
      return node;

    default:
      return convert_or_retype(node, target_type);
  }

  return convert_integer_operand(node, target_type, source_base, target_base, target_size, target_signed);
}

SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type)
{
  char saved_address_conversion = address_conversion;
  int target_kind;
  int source_base;
  int target_base;
  int target_signed;

  address_conversion = 0;
  if (node->opcode == EXPR_CONDITIONAL || node->opcode == EXPR_CONDITIONAL_EFFECTS)
    return convert_conditional_values(node, target_type, saved_address_conversion);

  if (!derivation_has_kind8(target_type))
    node = decay_operand(node);
  target_kind = target_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  if (node->type_header.kind_qualifiers == target_type->kind_qualifiers &&
      !target_type->derivation_count && !node->type_header.derivation_count &&
      (target_kind < CCM1Q_TYPE_KIND_ENUM || target_kind > CCM1Q_TYPE_KIND_UNION))
    return node;

  source_base = type_base_code(&node->type_header);
  target_base = type_base_code(target_type);
  target_signed = !(target_type->kind_qualifiers & CCM1Q_TYPE_UNSIGNED);

  if (compiler_options.dialect && source_base == CCM1Q_TYPE_KIND_STRUCT)
  {
    if (target_base == CCM1Q_TYPE_KIND_STRUCT)
    {
      if (convert_struct_value(target_type, &node, 0))
        return node;
    }
    else if (cxx_convert_class_value(&node->type_header, target_type, &node))
    {
      return node;
    }
  }

  if (target_base != CCM1Q_TYPE_KIND_VOID && !derivation_has_kind8(target_type))
  {
    const char *invalid_source = 0;
    switch (source_base)
    {
      case CCM1Q_TYPE_KIND_VOID:
      case CCM1Q_TYPE_KIND_STRUCT:
        invalid_source = base_type_names[source_base];
        break;
      case SDS_BASE_CODE_ARRAY:
        invalid_source = str_array;
        break;
      case SDS_BASE_CODE_FUNCTION:
        invalid_source = str_function_3;
        break;
    }
    if (invalid_source)
    {
      report_error_with_two_texts(str_cannot_cast, (int)cast_word_from, (int)invalid_source);
      return backend_convert_expression_type(make_int_constant(0), target_type);
    }
  }

  check_function_pointer_cast(node, target_type);
  if (source_base == CCM1Q_TYPE_KIND_BIT_FIELD)
  {
    SdsTypeHeader type = {.kind_qualifiers = bit_field_kind_code(&node->type_header)};
    SdsExpression *value = make_unary_node(EXPR_CONVERT, node, &type);
    return backend_convert_expression_type(value, target_type);
  }

  switch (target_base)
  {
    case SDS_BASE_CODE_ARRAY:
    case SDS_BASE_CODE_FUNCTION:
      report_error_with_two_texts(str_cannot_cast, (int)cast_word_to,
                                  (int)(target_base == SDS_BASE_CODE_ARRAY ? str_array_3 : str_function_5));
      return make_int_constant(0);

    case SDS_BASE_CODE_INDIRECT:
      return convert_to_pointer(node, target_type, source_base, saved_address_conversion);

    case CCM1Q_TYPE_KIND_VOID:
      if (node->opcode != EXPR_CONSTANT)
        return convert_or_retype(node, target_type);
      node->opcode = EXPR_VOID;
      node->type_header = *target_type;
      return node;

    case CCM1Q_TYPE_KIND_CHAR:
    case CCM1Q_TYPE_KIND_SHORT:
    case CCM1Q_TYPE_KIND_INT:
    case CCM1Q_TYPE_KIND_LONG:
    case CCM1Q_TYPE_KIND_ENUM:
      return convert_to_integer(node, target_type, source_base, target_base, target_signed,
                                saved_address_conversion);

    case CCM1Q_TYPE_KIND_FLOAT:
    case CCM1Q_TYPE_KIND_DOUBLE:
    case CCM1Q_TYPE_KIND_LONG_DOUBLE:
      return convert_to_float(node, target_type, source_base, target_base);

    case CCM1Q_TYPE_KIND_STRUCT:
      if (compiler_options.dialect && convert_struct_value(target_type, &node, 0))
        return node;
      report_error_with_two_texts(str_cannot_cast, (int)cast_word_to, (int)base_type_names[target_base]);
      return make_int_constant(0);

    case CCM1Q_TYPE_KIND_BIT_FIELD:
      {
        SdsTypeHeader type = {.kind_qualifiers = bit_field_kind_code(target_type)};
        return backend_convert_expression_type(node, &type);
      }
  }

  return convert_or_retype(node, target_type);
}
