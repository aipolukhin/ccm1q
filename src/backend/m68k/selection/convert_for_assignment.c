#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern SdsExpression *__cdecl cxx_initialize_reference(SdsTypeHeader *, SdsExpression *, int);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern SdsExpression *__cdecl cxx_convert_pointer(SdsTypeHeader *, SdsExpression *, int);
extern unsigned int __cdecl diagnostic_context_text(int);
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_different_pointer_types[];
extern unsigned int __cdecl types_assignable(SdsTypeHeader *, SdsTypeHeader *, unsigned int);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern int __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_no_conversion_to_defined[];
extern unsigned int __cdecl describe_type_text(SdsTypeHeader *);
extern char str_invalid[];
extern int __cdecl type_base_code(unsigned char *);
extern int __cdecl pointer_targets_compatible(SdsTypeHeader *, SdsTypeHeader *);
extern unsigned int __cdecl convert_struct_value(SdsTypeHeader *type_header, SdsExpression **, int);
extern SdsExpression *__cdecl cxx_convert_member_pointer(SdsTypeHeader *target_type, SdsExpression *expression, int argument_index);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_incompatible_type_3[];
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern unsigned int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **);
extern char str_incompatible_type[];
extern unsigned int __cdecl describe_type_for_message(SdsTypeHeader *type_header);
extern int __cdecl report_warning_with_two_texts(char *Format, int, int);
extern char str_casting_to[];
extern int __cdecl report_format2_0x1b(char *Format, int, int);
extern char implicit_cast_warning;
extern unsigned int warning_enabled(unsigned int, const char *, ...);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern char str_no_conversion_to_enumeration_t[];
extern int __cdecl argument_promotion_code(SdsTypeHeader *type_header);
extern int __cdecl integer_kind_code(SdsTypeHeader *type_header);
extern int __cdecl report_warning_with_text(char *Format, int);
extern char truncation_warning;
extern int __cdecl constant_fits_width(int, int);
extern short ccm_type_widths[];
SdsExpression *__cdecl convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int argument_index);

SdsExpression *__cdecl convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int argument_index)
{
  int enum_context_text;
  unsigned char target_promotion;
  int promotion_context_text;
  int narrowing_context_text;
  int pointer_context_text;
  int integer_context_text;
  int cast_context_text;
  int zero_context_text;
  SdsTypeDescriptor *class_descriptor;
  int class_context_text;
  int struct_context_text;
  int incompatible_context_text;
  int promotion_type_text;
  int cast_type_text;
  int zero_type_text;
  int class_name_text;
  int struct_type_text;
  unsigned int integer_ranks[16];
  int target_integer_kind;
  SdsTypeHeader *target_type;
  SdsTypeHeader *type_header;
  unsigned char promoted_type[8];
  SdsExpression *value_node;

  if ( derivation_has_kind8(first_type) )
    return (SdsExpression *)cxx_initialize_reference(first_type, node, argument_index);
  node = (SdsExpression *)decay_operand(node);
  value_node = node;
  type_header = &node->type_header;
  if ( !arithmetic_conversion_code(first_type, &node->type_header) )
  {
    if ( header_is_pointer(first_type) && (header_is_pointer(type_header) || compiler_options.dialect && derivation_has_kind16(type_header)) )
    {
      if ( compiler_options.dialect )
        return cxx_convert_pointer(first_type, node, argument_index);
      if ( !types_assignable(first_type, type_header, 4)
        && (type_header->derivation_count != 1
         || (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID
         || value_node->opcode != EXPR_CONSTANT
         || (value_node->flags & 8) != 0
         || value_node->value_or_left) )
      {
        pointer_context_text = diagnostic_context_text(argument_index);
        report_format_0x12(str_different_pointer_types, pointer_context_text);
      }
    }
    else
    {
      if ( ccm_header_is_integer(first_type) && header_is_pointer(type_header) )
        goto check_pointer_to_integer_assignment;
      if ( !header_is_pointer(first_type) || !ccm_header_is_integer(type_header) )
      {
        if ( type_base_code(first_type) == 10 )
        {
          if ( types_assignable(first_type, type_header, 0) )
          {
            return node;
          }
          else if ( compiler_options.dialect
                 && type_base_code(type_header) == 10
                 && pointer_targets_compatible(type_header, first_type)
                 || convert_struct_value(first_type, &node, argument_index) )
          {
            return node;
          }
          else
          {
            if ( compiler_options.dialect )
            {
              class_descriptor = struct_descriptor(first_type);
              class_name_text = (int)cxx_class_name_text((SdsSymbol *)class_descriptor);
              class_context_text = diagnostic_context_text(argument_index);
              report_error_with_two_texts(str_no_conversion_to_defined, class_context_text, class_name_text);
            }
            else
            {
              struct_type_text = describe_type_text(first_type);
              struct_context_text = diagnostic_context_text(argument_index);
              report_error_with_two_texts(str_invalid, struct_context_text, struct_type_text);
            }
            return 0;
          }
        }
        else if ( compiler_options.dialect
               && type_base_code(type_header) == 10
               && cxx_convert_class_value(type_header, first_type, &node) )
        {
          return node;
        }
        else if ( compiler_options.dialect && derivation_has_kind16(first_type) )
        {
          return (SdsExpression *)cxx_convert_member_pointer(first_type, node, argument_index);
        }
        else
        {
          incompatible_context_text = diagnostic_context_text(argument_index);
          report_error_with_text(str_incompatible_type_3, incompatible_context_text);
          return 0;
        }
      }
      if ( value_node->opcode != EXPR_CONSTANT || (value_node->flags & 8) != 0 || value_node->value_or_left )
      {
check_pointer_to_integer_assignment:
        if ( compiler_options.dialect )
        {
          integer_context_text = diagnostic_context_text(argument_index);
          report_error_with_text(str_incompatible_type, integer_context_text);
        }
        else
        {
          cast_type_text = describe_type_for_message(first_type);
          cast_context_text = diagnostic_context_text(argument_index);
          report_warning_with_two_texts(str_casting_to, cast_context_text, cast_type_text);
        }
      }
      else if ( !compiler_options.dialect && warning_enabled(compiler_options.additional_warning_level, &implicit_cast_warning) && argument_index )
      {
        zero_type_text = describe_type_for_message(first_type);
        zero_context_text = diagnostic_context_text(argument_index);
        report_format2_0x1b(&implicit_cast_warning, zero_context_text, zero_type_text);
      }
    }
    return backend_convert_expression_type(node, first_type);
  }
  if ( compiler_options.dialect && (first_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM && !types_assignable(first_type, type_header, 0) )
  {
    enum_context_text = diagnostic_context_text(argument_index);
    report_error_with_text(str_no_conversion_to_enumeration_t, enum_context_text);
  }
  if ( !argument_index || compiler_options.dialect )
  {
    target_type = first_type;
  }
  else
  {
    promoted_type[0] = argument_promotion_code(first_type);
    promoted_type[1] = 0;
    target_type = (SdsTypeHeader *)promoted_type;
  }
  if ( !compiler_options.dialect )
  {
    if ( warning_enabled(compiler_options.additional_warning_level, &implicit_cast_warning) )
    {
      if ( argument_index )
      {
        target_promotion = argument_promotion_code(first_type);
        if ( ((argument_promotion_code(type_header) & 0xF ^ target_promotion) & 0xF) != 0 )
        {
          promotion_type_text = describe_type_for_message(first_type);
          promotion_context_text = diagnostic_context_text(argument_index);
          report_format2_0x1b(&implicit_cast_warning, promotion_context_text, promotion_type_text);
        }
      }
    }
  }
  if ( warning_enabled(compiler_options.additional_warning_level, &truncation_warning) )
  {
    target_integer_kind = integer_kind_code(first_type) & 0xF;
    if ( target_integer_kind )
    {
      if ( (integer_kind_code(type_header) & 0xF) == 5 )
      {
        integer_ranks[2] = 1;
        integer_ranks[3] = 2;
        integer_ranks[4] = 3;
        integer_ranks[5] = 4;
        if ( (int)integer_ranks[target_integer_kind] < 4
          && (value_node->opcode != EXPR_CONSTANT
           || (value_node->flags & 8) != 0
           || !constant_fits_width(value_node->value_or_left, 8 * ccm_type_widths[target_integer_kind & 0xF])) )
        {
          narrowing_context_text = diagnostic_context_text(argument_index);
          report_warning_with_text(&truncation_warning, narrowing_context_text);
        }
      }
    }
  }
  return backend_convert_expression_type(node, target_type);
}
