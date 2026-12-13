/* Builds the callee node, resolves the member call arguments and emits the call. */
#include "compiler_abi.h"
extern int copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *cxx_resolve_member_call_arguments(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int, unsigned int *);
extern SdsSymbol *diagnostic_function_symbol;
extern SdsExpression *bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
SdsExpression *cxx_build_implicit_object_call(SdsSymbol *method_record, SdsExpression *object_expression, SdsExpression *argument_tree, unsigned int *result_flags_address);

SdsExpression *cxx_build_implicit_object_call(
        SdsSymbol *method_record,
        SdsExpression *object_expression,
        SdsExpression *argument_tree,
        unsigned int *result_flags_address)
{
  SdsTypeHeader method_type;
  SdsExpression *callee_node;

  copy_words8((unsigned int *)&method_type, (unsigned int *)&method_record->type_header);
  callee_node = make_symbol_value((SdsDerivationEntry *)method_record, &method_type, 0);
  argument_tree = cxx_resolve_member_call_arguments(&method_record, &callee_node->type_header, argument_tree, object_expression, 0, 0, result_flags_address);
  diagnostic_function_symbol = method_record;
  return bcall(argument_tree, callee_node);
}
