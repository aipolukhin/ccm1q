/* Count supplied arguments before inserting the leading object argument. Append marked defaults against the encoded formal parameter count. */
#include "compiler_abi.h"
extern int __cdecl cxx_argument_tree_count(const SdsExpression *arguments);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int argument, unsigned int arguments);
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsExpression *__cdecl cxx_append_default_call_arguments(SdsExpression *argument_tree, int formal_index, int formal_count, SdsTypeHeader *function_type);
SdsExpression *__cdecl cxx_resolve_call(SdsTypeHeader *function_type, SdsExpression *arguments, SdsExpression *leading_argument);

SdsExpression *__cdecl cxx_resolve_call(SdsTypeHeader *function_type, SdsExpression *arguments, SdsExpression *leading_argument)
{
    const int supplied_count = cxx_argument_tree_count(arguments);
    if (leading_argument)
        arguments = cxx_prepend_call_argument((unsigned int)leading_argument, (unsigned int)arguments);

    int default_count;
    int formal_count = cxx_count_function_parameters(&default_count, function_type, 8);
    if (formal_count < 0)
        formal_count = -(formal_count + 1);
    if (default_count && supplied_count < formal_count)
        return cxx_append_default_call_arguments(arguments, supplied_count, formal_count, function_type);
    return arguments;
}
