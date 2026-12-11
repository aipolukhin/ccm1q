/* 004163d5 cxx_resolve_call (READ: IDA. Count supplied arguments before inserting the leading object argument. Append marked defaults against the encoded formal parameter count.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_argument_tree_count(const SdsNodeCandidate *arguments) __asm__("FUN_004149d0");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int argument, unsigned int arguments) __asm__("FUN_00414a34");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNodeCandidate *__cdecl cxx_append_default_call_arguments(SdsNodeCandidate *argument_tree, int formal_index, int formal_count, SdsTypeHeaderCandidate *function_type) __asm__("FUN_00417505");
SdsNodeCandidate *__cdecl cxx_resolve_call(SdsTypeHeaderCandidate *function_type, SdsNodeCandidate *arguments, SdsNodeCandidate *leading_argument) __asm__("FUN_004163d5");

SdsNodeCandidate *__cdecl cxx_resolve_call(SdsTypeHeaderCandidate *function_type, SdsNodeCandidate *arguments, SdsNodeCandidate *leading_argument)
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
