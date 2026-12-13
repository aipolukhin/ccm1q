#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"

extern int diagnostic_function_symbol;
extern char str_empty_name;
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int ccm_template_error(char *Source);
extern char str_bcall_no_barg[];
int report_format2_0x1b(char *Format, int, int);
extern char str_without_prototype;
extern char str_call[];
unsigned int warning_enabled(unsigned int, const char *, ...);
SdsExpression *convert_call_argument(SdsExpression *argument_tree, int *argument_bytes, void **formal_cursor, int *argument_ordinal);
SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
unsigned int diagnostic_context_text(int);
int report_format_0x12(char *Format, int);
extern char str_too_few_arguments[];
extern char str_empty_name_3;
void ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int cxx_expand_inline_call(SdsExpression **, SdsExpression *, SdsTypeHeader *);
extern int function_call_count;
SdsExpression *make_typed_node(int opcode, SdsExpression *left, SdsExpression *right, unsigned int flags_or_third, SdsTypeHeader *result_type);
SdsExpression *bcall(SdsExpression *argument_tree, SdsExpression *callee_node)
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
  SdsSymbol *callee_symbol;

  callee_symbol = (SdsSymbol *)diagnostic_function_symbol;
  if ( callee_symbol )
    callee_name = callee_symbol->name;
  else
    callee_name = (char *)&str_empty_name;
  callee_type = callee_node->type_header;
  function_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&callee_type);
  if ( !function_descriptor )
    ccm_template_error(str_bcall_no_barg);
  has_prototype = (function_descriptor->flags_and_parameter_count & SDS_FUNCTION_HAS_PROTOTYPE) != 0;
  if ( has_prototype )
  {
    parameter_cursor = (SdsSymbol *)function_descriptor;
  }
  else
  {
    if ( !callee_symbol || !(callee_symbol->flags & SDS_SYMBOL_WARNED_MISSING_PROTOTYPE) )
    {
      if ( warning_enabled(compiler_options.additional_warning_level, &str_without_prototype) )
      {
        report_format2_0x1b(&str_without_prototype, (int)callee_name, (int)str_call);
        if ( callee_symbol )
          callee_symbol->flags |= SDS_SYMBOL_WARNED_MISSING_PROTOTYPE;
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
  callee_symbol = (SdsSymbol *)diagnostic_function_symbol;
  if ( callee_symbol )
    callee_name = callee_symbol->name;
  else
    callee_name = (char *)&str_empty_name_3;
  ccm_set_descriptor_count(function_descriptor, pushed_argument_bytes, callee_name, 1);
  ccm_header_base_step(&callee_type, &call_result_type);
  if ( compiler_options.dialect
    && *callee_name
    && (callee_symbol->flags & SDS_SYMBOL_INLINE) != 0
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
