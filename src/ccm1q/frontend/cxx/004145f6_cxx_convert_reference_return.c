/* 004145f6 cxx_convert_reference_return (READ: IDA. Convert each value branch of conditional opcodes 96 and 97 in order, or convert the leaf for assignment.) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl convert_for_assignment(SdsTypeHeaderCandidate *target, SdsNodeCandidate *value, int argument_index) __asm__("FUN_0040bcb5");
SdsNodeCandidate *__cdecl cxx_convert_reference_return(SdsTypeHeaderCandidate *target, SdsNodeCandidate *value, int argument_index) __asm__("FUN_004145f6");

/* O(number of visited conditional nodes plus conversions) time, O(tree depth) stack. */
SdsNodeCandidate *__cdecl cxx_convert_reference_return(SdsTypeHeaderCandidate *target, SdsNodeCandidate *value, int argument_index)
{
    if (value->opcode != 96 && value->opcode != 97)
        return convert_for_assignment(target, value, argument_index);

    SdsNodeCandidate *true_value = cxx_convert_reference_return(target, (SdsNodeCandidate *)value->value_hi_or_right_20, argument_index);
    SdsNodeCandidate *false_value = cxx_convert_reference_return(target, (SdsNodeCandidate *)value->flags_or_third_24, argument_index);
    value->value_hi_or_right_20 = (unsigned int)true_value;
    value->flags_or_third_24 = (unsigned int)false_value;
    return value;
}
