#include "compiler_abi.h"

extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern SdsTypeHeader *__cdecl integer_type_like(SdsTypeHeader *type_header, int signed_requested);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
SdsExpression *__cdecl convert_pointer_expression_to_signed_integer(SdsExpression *expression);

SdsExpression *__cdecl convert_pointer_expression_to_signed_integer(SdsExpression *expression)
{
    if (!header_is_pointer(&expression->type_header))
        return expression;
    SdsTypeHeader *target_type = integer_type_like(&expression->type_header, 1);
    return backend_convert_expression_type(expression, target_type);
}
