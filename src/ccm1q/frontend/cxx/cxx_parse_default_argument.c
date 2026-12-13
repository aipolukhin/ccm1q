/* Parses and converts a default argument under the default-expression diagnostic state and stores its node and scope marker. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int symbol_use_limit_active;
extern char *symbol_use_limit_message;
extern char str_illegal_use_of_auto_or_parameter[];
extern short symbol_use_limit_position;
extern SdsSymbol *internal_symbol_tail;
extern SdsExpression *__cdecl parse_nested(int, int);
extern int diagnostic_function_symbol;
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsExpression *__cdecl convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern void *__cdecl cxx_store_default_argument(SdsSymbol *, SdsSymbol *, SdsNameListBlock **, SdsNameListBlock **, int, int);
extern SdsNameListBlock *cxx_default_argument_fragments;
extern SdsNameListBlock *cxx_default_argument_scope_markers;
extern int default_argument_count;
int __cdecl cxx_parse_default_argument(SdsSymbol *formal_parameter, int argument_position);

int __cdecl cxx_parse_default_argument(SdsSymbol *formal_parameter, int argument_position)
{
  int saved_expression_mode;
  SdsExpression *expression;
  SdsExpression *converted_argument;
  SdsTypeHeader parameter_type;
  SdsSymbol *declaration_tail;

  symbol_use_limit_active = 1;
  symbol_use_limit_message = str_illegal_use_of_auto_or_parameter;
  symbol_use_limit_position = -1;
  declaration_tail = internal_symbol_tail;
  expression = parse_nested(2, 0);
  saved_expression_mode = diagnostic_function_symbol;
  diagnostic_function_symbol = 0;
  copy_words8((unsigned int *)&parameter_type, (const unsigned int *)&formal_parameter->type_header);
  converted_argument = convert_for_assignment(&parameter_type, expression, argument_position);
  if ( derivation_has_kind8(&parameter_type) )
    converted_argument = make_indirection(converted_argument);
  if ( declaration_tail == formal_parameter )
    cxx_store_default_argument(
      (SdsSymbol *)converted_argument,
      formal_parameter,
      &cxx_default_argument_fragments,
      &cxx_default_argument_scope_markers,
      0,
      0);
  else
    cxx_store_default_argument(
      (SdsSymbol *)converted_argument,
      declaration_tail,
      &cxx_default_argument_fragments,
      &cxx_default_argument_scope_markers,
      formal_parameter->default_argument_slot,
      default_argument_count);
  diagnostic_function_symbol = saved_expression_mode;
  symbol_use_limit_active = 0;
  return saved_expression_mode;
}
