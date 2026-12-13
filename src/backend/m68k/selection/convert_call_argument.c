#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int __cdecl diagnostic_context_text(int);
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_too_many_arguments[];
extern void __cdecl cxx_check_member_function_address(SdsExpression *, int, int);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern SdsExpression *__cdecl convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int);
extern int __cdecl make_int_constant(int);
extern int __cdecl argument_promotion_code(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_argument_cannot_be_void[];
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern unsigned int __cdecl clear_qualifiers(SdsTypeHeader *type_header, int, int);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeHeader signed_char_type_header;
extern unsigned int __cdecl make_temporary(SdsTypeHeader *type_header);
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl cxx_copy_construct(SdsExpression *, SdsExpression *);
extern int __cdecl make_typed_constant(int, unsigned int *);
extern unsigned int long_type_header[2];
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression stack_pointer_node;
extern unsigned int __cdecl make_assignment(int, unsigned int *, SdsExpression *node);
extern unsigned int __cdecl make_comma_expression(int, int, SdsExpression *);
extern SdsExpression *__cdecl make_unary_node(unsigned char, unsigned int, unsigned int *);
extern SdsExpression *__cdecl cxx_member_pointer_argument(SdsExpression *expression, SdsTypeHeader *argument_type);
extern int __cdecl cxx_passes_class_copy(const SdsTypeHeader *source_type);
SdsExpression *__cdecl convert_call_argument(SdsExpression *argument_tree, int *argument_bytes, void **formal_cursor, int *argument_ordinal);

SdsExpression *__cdecl convert_call_argument(
        SdsExpression *argument_tree,
        int *argument_bytes,
        void **formal_cursor,
        int *argument_ordinal)
{
  int too_many_context;
  unsigned short *temporary_copy;
  SdsExpression *stack_pointer_copy;
  SdsExpression *stack_pointer_bytes;
  SdsExpression *adjusted_stack_pointer;
  int temporary_assignment;
  unsigned int copy_sequence;
  SdsExpression *negative_size_constant;
  SdsTypeHeader argument_pointer_type;
  unsigned int *argument_temporary;
  SdsTypeHeader byte_pointer_type;
  SdsExpression *stack_adjustment;
  int argument_size;
  SdsExpression *converted_first;
  int bytes_before;
  SdsTypeHeader argument_type;
  SdsTypeHeader *argument_header;
  SdsSymbol *formal_record;
  SdsExpression *converted_rest;
  SdsExpression *class_copy;

  argument_header = &argument_tree->type_header;
  if ( argument_tree->opcode == EXPR_COMMA_KEEP_OPERANDS )
  {
    converted_first = convert_call_argument(
            (SdsExpression *)argument_header[3].derivation_table,
            argument_bytes,
            formal_cursor,
            argument_ordinal);
    converted_rest = convert_call_argument(
            (SdsExpression *)argument_tree->high_word_or_right,
            argument_bytes,
            formal_cursor,
            argument_ordinal);
    argument_header = &argument_tree->type_header;
    argument_tree->value_or_left = (unsigned int)converted_rest;
    *(unsigned int *)&argument_header[4].kind_qualifiers = converted_first;
    copy_words8(argument_header, converted_rest);
  }
  else
  {
    if ( *formal_cursor )
    {
      formal_record = *next_parameter_record((SdsSymbol **)formal_cursor, (SdsSymbol **)formal_cursor);
      if ( formal_record->record_class == SDS_SYMBOL_FORMAL_END )
      {
        *formal_cursor = 0;
        if ( (formal_record->formal_parameter_flags & 1) == 0 )
        {
          too_many_context = diagnostic_context_text(-1);
          report_format_0x12(str_too_many_arguments, too_many_context);
        }
        if ( compiler_options.dialect )
        {
          argument_header = &argument_tree->type_header;
          if ( (argument_tree->opcode == EXPR_SYMBOL || CCM1Q_LOW_U8(argument_header[1].derivation_index) == 13)
            && (header_is_pointer(argument_header) || derivation_has_kind16(argument_header))
            && derivation_kind_at(argument_header, 1) == 2 )
          {
            cxx_check_member_function_address(argument_tree, *argument_ordinal, -1);
          }
        }
      }
      else
      {
        copy_words8(&argument_type, &formal_record->type_header.kind_qualifiers);
        argument_tree = convert_for_assignment(&argument_type, argument_tree, *argument_ordinal);
        if ( !argument_tree )
          argument_tree = (SdsExpression *)make_int_constant(0);
      }
    }
    argument_header = &argument_tree->type_header;
    argument_type.kind_qualifiers = argument_promotion_code(&argument_tree->type_header);
    if ( argument_type.kind_qualifiers )
    {
      argument_type.derivation_count = 0;
      argument_tree = backend_convert_expression_type(argument_tree, &argument_type);
    }
    else if ( header_is_void(argument_header) )
    {
      ccm_raw_template_message(str_argument_cannot_be_void);
      argument_tree = (SdsExpression *)make_int_constant(0);
    }
    copy_words8(&argument_type, argument_tree);
    bytes_before = *argument_bytes;
    allocate_member_offset(argument_bytes, &argument_type, 3, 0);
    argument_size = *argument_bytes - bytes_before;
    ++*argument_ordinal;
    if ( compiler_options.dialect && cxx_passes_class_copy(&argument_type) )
    {
      if ( ccm_qualifier_test(&argument_type, 0xC0u, 3u) )
        clear_qualifiers(&argument_type, 192, 3);
      make_pointer_type(&argument_type, &argument_pointer_type);
      make_pointer_type(&signed_char_type_header, &byte_pointer_type);
      argument_temporary = (unsigned int *)make_temporary(&argument_pointer_type);
      temporary_copy = copy_expression_tree(argument_temporary);
      class_copy = (SdsExpression *)cxx_copy_construct((SdsExpression *)temporary_copy, (SdsExpression *)&argument_tree->type_header);
      negative_size_constant = (SdsExpression *)make_typed_constant(-argument_size, long_type_header);
      stack_pointer_copy = backend_copy_expression_node(&stack_pointer_node);
      stack_pointer_bytes = backend_convert_expression_type(stack_pointer_copy, &byte_pointer_type);
      stack_adjustment = (SdsExpression *)make_assignment(EXPR_ADD_ASSIGN, stack_pointer_bytes, negative_size_constant);
      adjusted_stack_pointer = backend_convert_expression_type(stack_adjustment, &argument_pointer_type);
      temporary_assignment = make_assignment(EXPR_ASSIGN, argument_temporary, adjusted_stack_pointer);
      copy_sequence = make_comma_expression(EXPR_COMMA, temporary_assignment, class_copy);
      argument_tree = make_unary_node(EXPR_PUSH_ARGUMENT, copy_sequence, &argument_type);
      argument_tree->flags |= EXPR_ARGUMENT_CLASS_COPY;
    }
    else
    {
      if ( derivation_has_kind16(&argument_type) )
        argument_tree = (SdsExpression *)cxx_member_pointer_argument(argument_tree, &argument_type);
      return make_unary_node(EXPR_PUSH_ARGUMENT, (unsigned int)argument_tree, &argument_type);
    }
  }
  return argument_tree;
}
