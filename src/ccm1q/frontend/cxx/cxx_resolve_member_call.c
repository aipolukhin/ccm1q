#include "compiler_abi.h"
extern SdsExpression *__cdecl cxx_resolve_member_call_arguments(SdsSymbol **selected_symbol, SdsTypeHeader *callee_type, SdsExpression *argument_tree, SdsExpression *object_expression, SdsSymbol *implicit_base_record, unsigned int call_flags, unsigned int *result_flags);
SdsExpression *__cdecl cxx_resolve_member_call(SdsSymbol **selected_symbol, SdsTypeHeader *callee_type, SdsExpression *argument_tree, SdsExpression *object_expression, SdsSymbol *implicit_base_record, unsigned int call_flags);

SdsExpression *__cdecl cxx_resolve_member_call(
                SdsSymbol **selected_symbol,
                SdsTypeHeader *callee_type,
                SdsExpression *argument_tree,
                SdsExpression *object_expression,
                SdsSymbol *implicit_base_record,
                unsigned int call_flags)
{
    /* Operator lookup and ordinary calls share the same ranking and binding. */
    return cxx_resolve_member_call_arguments(
                      selected_symbol,
                      callee_type,
                      argument_tree,
                      object_expression,
                      implicit_base_record,
                      call_flags,
                      0);
}
