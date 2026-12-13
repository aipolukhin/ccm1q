/* Expands a saved inline expression using up to eight actual arguments. For calls that stay out of line, queues the callee and emits the original warning when requested. */
#include "compiler_abi.h"
#include "options_file.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsSymbol *diagnostic_function_symbol;
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int);
extern SdsNameListBlock *cxx_inline_fragments;
extern int cxx_saved_inline_count;
extern SdsNameListBlock *cxx_inline_scope_markers;
extern SdsSymbol *current_function_symbol;
extern int __cdecl cxx_count_function_parameters(int *, const SdsTypeHeader *, unsigned int);
extern char __cdecl ccm_template_error(char *) __attribute__((noreturn));
extern char str_cxxinlf[];
extern char str_cxxinlf_2[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **, SdsSymbol **);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *, SdsTypeHeader *);
extern int __cdecl header_is_arithmetic(SdsTypeHeader *);
extern int __cdecl has_side_effects(int);
extern void __cdecl cxx_mark_inline_arguments(const SdsExpression *, SdsSymbol *const *, int *, int);
extern int __cdecl make_temporary(SdsTypeHeader *);
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *);
extern int __cdecl make_comma_expression(int, unsigned char *, unsigned char *);
extern int __cdecl cxx_copy_saved_argument_parameters(SdsSymbol *);
extern SdsExpression *__cdecl cxx_copy_saved_argument_tree(unsigned int *, SdsSymbol *, SdsSymbol **);
extern SdsExpression *__cdecl cxx_substitute_inline_arguments(SdsExpression *, SdsSymbol *const *, SdsExpression *const *, int, int *);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsTypeHeader void_type_header;
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *);
extern int __cdecl header_is_void(unsigned char *);
extern SdsExpression *__cdecl make_unary_node(unsigned char, unsigned int, unsigned int *);
extern int __cdecl cxx_argument_tree_count(const SdsExpression *);
extern int cxx_suppress_lifetime_inlining;
extern short __cdecl queue_cxx_static_initializer(SdsSymbol *);
extern char __cdecl report_warning_with_text(char *, int);
extern char str_inline_used_before_definition[];
int __cdecl cxx_expand_inline_call(SdsExpression **result, SdsExpression *argument_tree, SdsTypeHeader *result_type);

int __cdecl cxx_expand_inline_call(SdsExpression **result, SdsExpression *argument_tree, SdsTypeHeader *result_type)
{
  SdsSymbol *callee = diagnostic_function_symbol;
  if ( (callee->flags & 0x4000) != 0 && callee->record_class == 8 )
  {
    SdsExpression *saved_expression = 0;
    SdsSymbol *saved_formals;
    if ( diagnostic_function_symbol != current_function_symbol )
    {
      saved_expression = (SdsExpression *)get_compiler_list_entry(cxx_inline_fragments, callee->payload, cxx_saved_inline_count, 0);
      saved_formals = (SdsSymbol *)get_compiler_list_entry(cxx_inline_scope_markers, callee->payload, cxx_saved_inline_count, 0);
    }
    if ( saved_expression && ((callee->flags & 0x8000) == 0 || !cxx_suppress_lifetime_inlining) )
    {
      int marked_formals;
      const int argument_count = cxx_count_function_parameters(&marked_formals, &callee->type_header, 0);
      if ( argument_count <= 8 && cxx_argument_tree_count(argument_tree) >= argument_count )
      {
        /* Keep arguments, formals, and replacements in call order. */
        SdsExpression *arguments[8];
        SdsSymbol *formals[8];
        int needs_temporary[8];
        SdsExpression *expression = 0;
        if ( argument_count )
        {
          int remaining = argument_count;
          SdsExpression *argument = argument_tree;
          while ( remaining > 1 && argument && argument->opcode == EXPR_COMMA_KEEP_OPERANDS )
          {
            SdsExpression *list = argument;
            argument = (SdsExpression *)list->value_or_left;
            if ( argument->opcode != EXPR_PUSH_ARGUMENT )
              ccm_template_error(str_cxxinlf);
            arguments[--remaining] = (SdsExpression *)argument->value_or_left;
            argument = (SdsExpression *)list->high_word_or_right;
          }
          if ( !argument || argument->opcode != EXPR_PUSH_ARGUMENT )
            ccm_template_error(str_cxxinlf_2);
          arguments[--remaining] = (SdsExpression *)argument->value_or_left;

          SdsSymbol *cursor = (SdsSymbol *)ccm_function_descriptor(&diagnostic_function_symbol->type_header);
          for ( int index = 0; ; ++index )
          {
            SdsSymbol *formal = *next_parameter_record(&cursor, &cursor);
            if ( formal->record_class == SDS_SYMBOL_FORMAL_END )
              break;
            formals[index] = cursor;
            if ( header_is_arithmetic(&cursor->type_header) )
              arguments[index] = backend_convert_expression_type(arguments[index], &cursor->type_header);
          }
          int index;
          for ( index = 0; index < argument_count; ++index )
            needs_temporary[index] = has_side_effects((int)arguments[index]);
          for ( index = 0; index < argument_count && needs_temporary[index]; ++index )
            ;
          if ( index != argument_count )
            cxx_mark_inline_arguments(saved_expression, formals, needs_temporary, argument_count);
          for ( index = 0; index < argument_count; ++index )
          {
            if ( needs_temporary[index] )
            {
              SdsExpression *temporary = (SdsExpression *)make_temporary(&arguments[index]->type_header);
              SdsExpression *original_argument = arguments[index];
              unsigned char *temporary_copy = (unsigned char *)copy_expression_tree((unsigned int *)temporary);
              SdsExpression *assignment = make_assignment(EXPR_ASSIGN, temporary_copy, original_argument);
              arguments[index] = temporary;
              if ( expression )
                expression = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)expression, (unsigned char *)assignment);
              else
                expression = assignment;
            }
          }
        }
        SdsSymbol **active_formals = (SdsSymbol **)cxx_copy_saved_argument_parameters(saved_formals);
        SdsExpression *inline_body = cxx_copy_saved_argument_tree((unsigned int *)saved_expression, saved_formals, active_formals);
        if ( expression )
          expression = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)expression, (unsigned char *)inline_body);
        else
          expression = inline_body;
        if ( argument_count )
        {
          int replaced;
          expression = cxx_substitute_inline_arguments(expression, formals, arguments, argument_count, &replaced);
        }
        if ( header_is_void((unsigned char *)result_type) || (diagnostic_function_symbol->flags & 0x8000) != 0 )
        {
          SdsExpression *zero = make_int_constant(0);
          SdsExpression *void_value = backend_convert_expression_type(zero, &void_type_header);
          expression = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)expression, (unsigned char *)void_value);
        }
        else if ( derivation_has_kind8(result_type) )
          copy_words8((unsigned int *)&expression->type_header, (const unsigned int *)result_type);
        else
          expression = backend_convert_expression_type(expression, result_type);

        SdsTypeHeader expression_type;
        copy_words8((unsigned int *)&expression_type, (const unsigned int *)&expression->type_header);
        *result = make_unary_node(EXPR_INLINE_CALL_RESULT, (unsigned int)expression, (unsigned int *)&expression_type);
        return 1;
      }
    }
    queue_cxx_static_initializer(diagnostic_function_symbol);
    if ( !saved_expression )
      diagnostic_function_symbol->flags &= ~0x4000u;
  }
  if ( (callee->flags & 0x4000) != 0 && callee->record_class != SDS_SYMBOL_MEMBER )
  {
    if ( compiler_options.warn_on_deferred_inline && (diagnostic_function_symbol->flags & 0x400) == 0 )
      report_warning_with_text(str_inline_used_before_definition, (int)diagnostic_function_symbol->name);
    queue_cxx_static_initializer(diagnostic_function_symbol);
  }
  return 0;
}
