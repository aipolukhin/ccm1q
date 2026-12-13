/* Builds a member call through the implicit-object wrapper with its optional argument flags cleared. */
#include "compiler_abi.h"
extern SdsExpression *__cdecl cxx_build_implicit_object_call(SdsSymbol *, SdsExpression *, SdsExpression *, unsigned int *);
SdsExpression *__cdecl cxx_call_with_implicit_object(SdsSymbol *method_record, SdsExpression *object_expression, SdsExpression *argument_tree);

SdsExpression *__cdecl cxx_call_with_implicit_object(SdsSymbol *method_record, SdsExpression *object_expression, SdsExpression *argument_tree)
{
  return cxx_build_implicit_object_call(method_record, object_expression, argument_tree, 0);
}
