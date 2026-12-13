/* Convert an expression to the requested target type.
 * Convert the value arms of a conditional independently. Fold constants in
 * their encoded integer or floating form before emitting a runtime cast. */
#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern char address_conversion;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern int __cdecl report_warning_with_text(char *Format, int);
extern char str_empty_conversion_warning;
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl function_pointer_conversion_check(unsigned int *, unsigned int *, unsigned int *);
extern void __cdecl cxx_check_member_function_address(SdsExpression *, int, int);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_unary_node(unsigned char, unsigned int, unsigned int *);
extern int __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_cannot_cast[];
extern char cast_word_to[];
extern char str_array_3[];
extern char str_function_5[];
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern int __cdecl types_compatible(SdsTypeHeader *first, SdsTypeHeader *second);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern unsigned int __cdecl fold_constant_to_pointer_class(unsigned int *constant_word, int target_type_class);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_convert_between_floats_an[];
extern int __cdecl cxx_convert_class_pointer(SdsExpression **, SdsTypeHeader *);
extern SdsTypeHeader *__cdecl integer_type_like(SdsTypeHeader *type_header, int signed_requested);
extern SdsTypeHeader unsigned_long_type_header;
extern SdsTypeHeader long_type_header;
extern int __cdecl integer_to_double(unsigned int *destination, int integer, int signed_value);
extern void __cdecl round_node_float_constant(SdsExpression *node);
extern short ccm_type_widths[];
extern int __cdecl enum_kind_code(SdsTypeHeader *type_header);
extern unsigned int __cdecl double_to_integer(unsigned int *destination, const unsigned int *words);
extern void __cdecl normalize_constant(SdsExpression *node);
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
extern int __cdecl register_class_fits(SdsTypeHeader *type_header, SdsExpression *node);
extern SdsExpression *__cdecl make_binary_folded(int opcode, SdsExpression *first, SdsExpression *second);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern int __cdecl low_part_offset(SdsTypeHeader *narrow_type, SdsTypeHeader *wide_type);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl integer_kind_code(SdsTypeHeader *type_header);
extern int __cdecl header_is_bit_field(unsigned char *);
extern unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size);
extern const char *base_type_names[];
extern unsigned int __cdecl convert_struct_value(SdsTypeHeader *type_header, SdsExpression **, unsigned int);
extern char cast_word_from[];
extern char str_array[];
extern char str_function_3[];
extern unsigned int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **);
SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);

SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type)
{
  SdsExpression *converted_node;
  SdsExpression *zero_for_bad_source;
  SdsExpression *zero_for_aggregate_source;
  SdsExpression *bit_field_convert;
  int convert_operand_size;
  char target_integer_kind;
  SdsExpression *converted_right;
  int factor_size;
  unsigned int folded_value;
  int pointer_constant_class;
  SdsExpression *zero_for_float_pointer;
  int target_pointer_class;
  int source_pointer_class;
  SdsTypeHeader *intermediate_integer_type;
  SdsExpression *integer_intermediate;
  SdsTypeHeader *bad_source_target;
  SdsTypeHeader *aggregate_source_target;
  SdsTypeHeader *bit_field_target;
  int pointer_fold_size;
  SdsTypeHeader *float_pointer_target;
  SdsTypeHeader *pointer_retry_target;
  int opcode;
  char *conversion_warning;
  SdsExpression *else_value;
  SdsExpression *then_value;
  int source_base;
  unsigned int integer_word;
  int target_signed;
  int target_size;
  SdsTypeHeader work_type;
  SdsTypeHeader *type_header;
  char saved_address_conversion;
  SdsExpression *inner_node;
  int target_base;

  saved_address_conversion = address_conversion;
  address_conversion = 0;
  type_header = &node->type_header;
  if ( node->opcode == EXPR_CONDITIONAL || node->opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    then_value = (SdsExpression *)node->high_word_or_right;
    else_value = (SdsExpression *)node->flags_or_third;
    if ( then_value )
    {
      address_conversion = saved_address_conversion;
      then_value = backend_convert_expression_type(then_value, target_type);
    }
    if ( else_value )
    {
      address_conversion = saved_address_conversion;
      else_value = backend_convert_expression_type((SdsExpression *)node->flags_or_third, target_type);
    }
    type_header = &node->type_header;
    node->high_word_or_right = (unsigned int)then_value;
    node->flags_or_third = (unsigned int)else_value;
    if ( then_value )
      copy_words8(type_header, then_value);
    else
      copy_words8(type_header, else_value);
    return node;
  }
  else
  {
    if ( !derivation_has_kind8(target_type) )
      node = decay_operand(node);
    type_header = &node->type_header;
    if ( node->type_header.kind_qualifiers != target_type->kind_qualifiers
      || target_type->derivation_count
      || type_header->derivation_count
      || (target_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= 9 && (target_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= 0xC )
    {
      source_base = type_base_code(type_header);
      target_base = type_base_code(target_type);
      target_signed = (target_type->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) == 0;
      if ( compiler_options.dialect
        && source_base == 10
        && (target_base == 10 && convert_struct_value(target_type, &node, 0) || target_base != 10 && cxx_convert_class_value(type_header, target_type, &node)) )
      {
        return node;
      }
      else if ( target_base == 1 || derivation_has_kind8(target_type) || source_base != 1 && source_base != 10 )
      {
        if ( target_base == 1 || derivation_has_kind8(target_type) || source_base != 768 && source_base != 512 )
        {
          for ( inner_node = node; inner_node->opcode == EXPR_COMMA; inner_node = (SdsExpression *)inner_node->high_word_or_right )
            ;
          type_header = &inner_node->type_header;
          if ( (inner_node->opcode != EXPR_CONSTANT || !ccm_header_is_integer(type_header) && !header_is_pointer(type_header))
            && function_pointer_conversion_check(type_header, target_type, &conversion_warning) == 3 )
          {
            report_warning_with_text(conversion_warning, (int)&str_empty_conversion_warning);
          }
          type_header = &node->type_header;
          if ( compiler_options.dialect )
          {
            type_header = &node->type_header;
            if ( (node->opcode == EXPR_SYMBOL || node->opcode == EXPR_PC_RELATIVE_SYMBOL)
              && (header_is_pointer(type_header) || derivation_has_kind16(type_header))
              && derivation_kind_at(type_header, 1) == 2 )
            {
              cxx_check_member_function_address(node, 0, -1);
            }
          }
          if ( source_base == 11 )
          {
            work_type = (SdsTypeHeader){.kind_qualifiers = bit_field_kind_code(type_header)};
            bit_field_target = target_type;
            bit_field_convert = make_unary_node(EXPR_CONVERT, (unsigned int)node, &work_type);
            return backend_convert_expression_type(bit_field_convert, bit_field_target);
          }
          else if ( target_base > 256 )
          {
            if ( target_base == 512 || target_base == 768 )
            {
              report_error_with_two_texts(str_cannot_cast, (int)cast_word_to, (int)(target_base == 768 ? str_array_3 : str_function_5));
              return make_int_constant(0);
            }
            else
            {
convert_pointer_type:
              if ( !types_compatible(target_type, type_header) )
                return make_unary_node(EXPR_CONVERT, (unsigned int)node, target_type);
              copy_words8(node, target_type);
              return node;
            }
          }
          else if ( target_base == 256 )
          {
            if ( (derivation_has_kind8(target_type) || derivation_has_kind16(target_type)) && cxx_convert_class_pointer(&node, target_type) )
            {
              return node;
            }
            else
            {
              ccm_header_base_step(target_type, &work_type);
              switch ( source_base )
              {
                case 2:
                case 3:
                case 4:
                case 5:
                case 9:
                  type_header = &node->type_header;
                  if ( saved_address_conversion )
                  {
                    node->flags |= 4u;
                    node->saved_type_class = backend_type_class(type_header);
                  }
                  if ( node->opcode != EXPR_CONSTANT
                    || (node->flags & 8) != 0 )
                  {
                    goto convert_pointer_type;
                  }
                  type_header = &node->type_header;
                  target_pointer_class = backend_type_class(target_type);
                  fold_constant_to_pointer_class(&node->value_or_left, target_pointer_class);
                  copy_words8(type_header, target_type);
                  return node;
                case 6:
                case 7:
                case 8:
report_invalid_float_pointer_conversion:
                  ccm_raw_template_message(str_cannot_convert_between_floats_an);
                  float_pointer_target = target_type;
                  zero_for_float_pointer = make_int_constant(0);
                  return backend_convert_expression_type(zero_for_float_pointer, float_pointer_target);
                case 256:
                  if ( compiler_options.dialect && cxx_convert_class_pointer(&node, target_type) )
                    return node;
                  type_header = &node->type_header;
                  source_pointer_class = backend_type_class(&node->type_header);
                  if ( source_pointer_class == backend_type_class(target_type) )
                    goto convert_pointer_type;
                  pointer_retry_target = target_type;
                  intermediate_integer_type = integer_type_like(type_header, 0);
                  integer_intermediate = backend_convert_expression_type(node, intermediate_integer_type);
                  converted_node = backend_convert_expression_type(integer_intermediate, pointer_retry_target);
                  break;
                default:
                  goto convert_pointer_type;
              }
            }
          }
          else
          {
            switch ( target_base )
            {
              case 1:
                if ( node->opcode != EXPR_CONSTANT )
                  goto convert_pointer_type;
                type_header = &node->type_header;
                node->opcode = EXPR_VOID;
                copy_words8(type_header, target_type);
                return node;
              case 2:
              case 3:
              case 4:
              case 5:
                goto convert_integer_width;
              case 6:
              case 7:
              case 8:
                if ( node->opcode != EXPR_CONSTANT
                  || (node->flags & 8) != 0 )
                {
                  goto convert_pointer_type;
                }
                switch ( source_base )
                {
                  case 2:
                  case 3:
                  case 4:
                  case 9:
                    node = backend_convert_expression_type(
                             node,
                             (type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) ? &unsigned_long_type_header : &long_type_header);
                    type_header = &node->type_header;
                    goto convert_integer_constant_to_float;
                  case 5:
convert_integer_constant_to_float:
                    {
                      unsigned int converted_words[2];
                      integer_to_double(converted_words, (int)node->value_or_left,
                                        (node->type_header.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) == 0);
                      node->value_or_left = converted_words[0];
                      node->high_word_or_right = converted_words[1];
                    }
                    goto round_to_target_float_width;
                  case 6:
                  case 7:
                  case 8:
round_to_target_float_width:
                    if ( ccm_type_widths[target_base] == 4 )
                      round_node_float_constant(node);
                    break;
                  case 256:
                    goto report_invalid_float_pointer_conversion;
                  default:
                    break;
                }
                copy_words8(node, target_type);
                return node;
              case 9:
                target_base = enum_kind_code(target_type) & 0xF;
convert_integer_width:
                target_size = ccm_type_widths[target_base];
                switch ( source_base )
                {
                  case 2:
                  case 3:
                  case 4:
                  case 5:
                    goto convert_by_node_opcode;
                  case 6:
                  case 7:
                  case 8:
                    if ( node->opcode != EXPR_CONSTANT
                      || (node->flags & 8) != 0 )
                    {
                      goto convert_pointer_type;
                    }
                    {
                      const unsigned int source_words[] = {node->value_or_left, node->high_word_or_right};
                      double_to_integer(&integer_word, source_words);
                    }
                    type_header = &node->type_header;
                    node->value_or_left = integer_word;
                    source_base = 5;
                    type_header->kind_qualifiers = CCM1Q_TYPE_KIND_LONG;
                    type_header->derivation_count = 0;
                    normalize_constant((SdsExpression *)type_header);
                    goto normalize_enum_source_type;
                  case 9:
normalize_enum_source_type:
                    if ( source_base == 9 )
                      source_base = enum_kind_code(type_header) & 0xF;
convert_by_node_opcode:
                    switch ( node->opcode )
                    {
                      case EXPR_CONSTANT:
                        if ( (node->flags & 8) != 0 )
                          goto convert_pointer_type;
                        type_header = &node->type_header;
                        folded_value = fold_to_width(
                                                               node->value_or_left,
                                                               8 * target_size,
                                                               target_signed);
                        node->value_or_left = folded_value;
                        copy_words8(type_header, target_type);
                        converted_node = node;
                        break;
                      case EXPR_REGISTER:
                        if ( !register_class_fits(target_type, node) )
                          goto convert_pointer_type;
                        copy_words8(node, target_type);
                        converted_node = node;
                        break;
                      case EXPR_NEGATE:
                      case EXPR_COMPLEMENT:
                      case EXPR_ADD:
                      case EXPR_MULTIPLY:
                      case EXPR_SHIFT_LEFT:
                      case EXPR_BITWISE_AND:
                      case EXPR_BITWISE_XOR:
                      case EXPR_BITWISE_OR:
                        if ( ccm_type_widths[source_base] > target_size )
                        {
                          work_type = (SdsTypeHeader){.kind_qualifiers = target_base | target_type->kind_qualifiers & CCM1Q_TYPE_UNSIGNED};
                          inner_node = backend_convert_expression_type((SdsExpression *)node->value_or_left, &work_type);
                          type_header = &node->type_header;
                          node->value_or_left = (unsigned int)inner_node;
                          if ( (backend_opcode_class_flags[(signed char)node->opcode] & EXPR_CLASS_BINARY) != 0
                            && node->opcode != EXPR_SHIFT_LEFT )
                          {
                            opcode = (signed char)node->opcode;
                            converted_right = backend_convert_expression_type((SdsExpression *)node->high_word_or_right, &work_type);
                            inner_node = make_binary_folded(opcode, inner_node, converted_right);
                            type_header = &node->type_header;
                            copy_words48((ccm1q_expression_view *)node, (const ccm1q_expression_view *)inner_node);
                          }
                          copy_words8(type_header, &work_type);
                        }
                        goto convert_pointer_type;
                      case EXPR_INDIRECTION:
                        target_size = low_part_offset(target_type, type_header);
                        if ( target_size < 0 )
                          goto convert_pointer_type;
                        copy_words8(&work_type, &((SdsExpression *)node->value_or_left)->type_header);
                        inner_node = make_typed_constant(target_size, &work_type);
                        work_type.kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
                        work_type.derivation_count = 1;
                        work_type.derivation_index = -4;
                        type_header = &node->type_header;
                        copy_words8((unsigned int *)node->value_or_left, &work_type);
                        inner_node = make_addition_expression((SdsExpression *)node->value_or_left, inner_node);
                        type_header = &node->type_header;
                        node->value_or_left = (unsigned int)inner_node;
                        copy_words8(type_header, target_type);
                        converted_node = node;
                        break;
                      case EXPR_CONVERT:
                        if ( ccm_type_widths[source_base] > target_size )
                        {
                          inner_node = (SdsExpression *)node->value_or_left;
                          copy_words8(&work_type, inner_node);
                          if ( !ccm_header_is_integer(&work_type) || header_is_bit_field(&work_type) )
                          {
                            type_header = &node->type_header;
                          }
                          else
                          {
                            convert_operand_size = backend_type_size_bytes(&work_type);
                            if ( convert_operand_size < target_size )
                            {
                              type_header = &node->type_header;
                              node->type_header.kind_qualifiers &= 0xF0u;
                              target_integer_kind = integer_kind_code(target_type);
                              type_header->kind_qualifiers |= target_integer_kind & 0xF;
                            }
                            else
                            {
                              node = inner_node;
                              type_header = &inner_node->type_header;
                            }
                          }
                        }
                        goto convert_pointer_type;
                      case EXPR_MULTIPLY_BYTES:
                      case EXPR_MULTIPLY_WORDS:
                        factor_size = backend_type_size_bytes((SdsTypeHeader *)node->value_or_left);
                        if ( factor_size == target_size )
                        {
                          work_type = (SdsTypeHeader){.kind_qualifiers = target_base | target_type->kind_qualifiers & CCM1Q_TYPE_UNSIGNED};
                          type_header = &node->type_header;
                          node->opcode = EXPR_MULTIPLY;
                          copy_words8(type_header, &work_type);
                        }
                        goto convert_pointer_type;
                      default:
                        goto convert_pointer_type;
                    }
                    break;
                  case 256:
                    type_header = &node->type_header;
                    if ( saved_address_conversion )
                    {
                      node->flags |= 4u;
                      node->saved_type_class = backend_type_class(type_header);
                    }
                    if ( node->opcode != EXPR_CONSTANT
                      || (node->flags & 8) != 0 )
                    {
                      goto convert_pointer_type;
                    }
                    type_header = &node->type_header;
                    pointer_fold_size = target_size;
                    pointer_constant_class = backend_type_class(&node->type_header);
                    fold_pointer_constant(&node->value_or_left, pointer_constant_class, pointer_fold_size);
                    copy_words8(type_header, target_type);
                    normalize_constant((SdsExpression *)type_header);
                    converted_node = node;
                    break;
                  default:
                    goto convert_pointer_type;
                }
                break;
              case 10:
                if ( compiler_options.dialect && convert_struct_value(target_type, &node, 0) )
                {
                  converted_node = node;
                }
                else
                {
                  report_error_with_two_texts(str_cannot_cast, (int)cast_word_to, (int)base_type_names[target_base]);
                  converted_node = make_int_constant(0);
                }
                break;
              case 11:
                work_type = (SdsTypeHeader){.kind_qualifiers = bit_field_kind_code(target_type)};
                converted_node = backend_convert_expression_type(node, &work_type);
                break;
              default:
                goto convert_pointer_type;
            }
          }
        }
        else
        {
          report_error_with_two_texts(str_cannot_cast, (int)cast_word_from, (int)(source_base == 768 ? str_array : str_function_3));
          aggregate_source_target = target_type;
          zero_for_aggregate_source = make_int_constant(0);
          return backend_convert_expression_type(zero_for_aggregate_source, aggregate_source_target);
        }
      }
      else
      {
        report_error_with_two_texts(str_cannot_cast, (int)cast_word_from, (int)base_type_names[source_base]);
        bad_source_target = target_type;
        zero_for_bad_source = make_int_constant(0);
        return backend_convert_expression_type(zero_for_bad_source, bad_source_target);
      }
    }
    else
    {
      return node;
    }
  }
  return converted_node;
}
