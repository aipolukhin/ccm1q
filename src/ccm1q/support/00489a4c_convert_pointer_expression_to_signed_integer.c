/* 00489a4c converts a pointer expression to the signed integer type of
 * the same size, using the usual backend conversion path. */
#include "ccm1q_raw.h"

extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern SdsTypeHeaderCandidate *__cdecl integer_type_like(SdsTypeHeaderCandidate *type_header, int signed_requested) __asm__("FUN_0041fe5a");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
SdsNodeCandidate *__cdecl convert_pointer_expression_to_signed_integer(SdsNodeCandidate *expression) __asm__("FUN_00489a4c");

SdsNodeCandidate *__cdecl convert_pointer_expression_to_signed_integer(SdsNodeCandidate *expression)
{
    if (!header_is_pointer(&expression->type_header))
        return expression;
    SdsTypeHeaderCandidate *target_type = integer_type_like(&expression->type_header, 1);
    return backend_convert_expression_type(expression, target_type);
}
