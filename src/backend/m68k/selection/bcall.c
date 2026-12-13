#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern int diagnostic_function_symbol;
extern char str_empty_name;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bcall_no_barg[];
extern int __cdecl report_format2_0x1b(char *Format, int, int);
extern char str_without_prototype;
extern char str_call[];
extern unsigned int warning_enabled(unsigned int, const char *, ...);
extern SdsExpression *__cdecl convert_call_argument(SdsExpression *argument_tree, int *argument_bytes, void **formal_cursor, int *argument_ordinal);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int __cdecl diagnostic_context_text(int);
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_too_few_arguments[];
extern char str_empty_name_3;
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl cxx_expand_inline_call(SdsExpression **, SdsExpression *, SdsTypeHeader *);
extern int function_call_count;
extern SdsExpression *__cdecl make_typed_node(int opcode, SdsExpression *left, SdsExpression *right, unsigned int flags_or_third, SdsTypeHeader *result_type);
SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node);

SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node)
{
  int diagnostic_prefix;
  int saved_diagnostic_symbol;
  int pushed_argument_bytes;
  char *callee_name;
  bool has_prototype;
  SdsExpression *dialect_call_node;
  SdsTypeHeader call_result_type;
  int argument_ordinal;
  SdsFunctionDescriptor *function_descriptor;
  SdsSymbol *parameter_cursor;
  SdsTypeHeader callee_type;

  if ( diagnostic_function_symbol )
    callee_name = (char *)(diagnostic_function_symbol + 48);
  else
    callee_name = (char *)&str_empty_name;
  copy_words8(&callee_type, callee_node);
  function_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&callee_type);
  if ( !function_descriptor )
    ccm_template_error(str_bcall_no_barg);
  has_prototype = (function_descriptor->flags_and_parameter_count & 1) != 0;
  if ( has_prototype )
  {
    parameter_cursor = (SdsSymbol *)function_descriptor;
  }
  else
  {
    if ( !diagnostic_function_symbol || (*(unsigned char *)(diagnostic_function_symbol + 10) & 1) == 0 )
    {
      if ( warning_enabled(compiler_options.additional_warning_level, &str_without_prototype) )
      {
        report_format2_0x1b(&str_without_prototype, (int)callee_name, (int)str_call);
        if ( diagnostic_function_symbol )
          *(unsigned int *)(diagnostic_function_symbol + 8) |= 0x10000u;
      }
    }
    parameter_cursor = 0;
  }
  pushed_argument_bytes = 0;
  if ( argument_tree )
  {
    saved_diagnostic_symbol = diagnostic_function_symbol;
    argument_ordinal = 1;
    argument_tree = convert_call_argument(argument_tree, &pushed_argument_bytes, (void **)&parameter_cursor, &argument_ordinal);
    diagnostic_function_symbol = saved_diagnostic_symbol;
  }
  if ( has_prototype )
  {
    if ( parameter_cursor )
    {
      next_parameter_record(&parameter_cursor, &parameter_cursor);
      if ( parameter_cursor->record_class != SDS_SYMBOL_FORMAL_END )
      {
        diagnostic_prefix = diagnostic_context_text(-1);
        report_format_0x12(str_too_few_arguments, diagnostic_prefix);
      }
    }
  }
  if ( diagnostic_function_symbol )
    callee_name = (char *)(diagnostic_function_symbol + 48);
  else
    callee_name = (char *)&str_empty_name_3;
  ccm_set_descriptor_count(function_descriptor, pushed_argument_bytes, callee_name, 1);
  ccm_header_base_step(&callee_type, &call_result_type);
  if ( compiler_options.dialect
    && *callee_name
    && (*(unsigned char *)(diagnostic_function_symbol + 9) & 0x40) != 0
    && cxx_expand_inline_call(&dialect_call_node, argument_tree, &call_result_type) )
  {
    return dialect_call_node;
  }
  ++function_call_count;
  if ( argument_tree )
    return make_typed_node(EXPR_CALL_WITH_ARGUMENTS, argument_tree, callee_node, pushed_argument_bytes, &call_result_type);
  else
    return make_typed_node(EXPR_CALL_NO_ARGUMENTS, callee_node, 0, pushed_argument_bytes, &call_result_type);
}
