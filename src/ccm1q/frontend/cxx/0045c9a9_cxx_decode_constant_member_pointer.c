/* 0045c9a9 cxx_decode_constant_member_pointer (READ: IDA. Decode a constant displacement, a member record, or its cast wrapper. Preserve the cast type when resolving the wrapped constant.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_member_pointer_constant(SdsNodeCandidate *expression, SdsNominalRecordCandidate *expected_owner, int *member_offset, int *virtual_offset) __asm__("FUN_0045e256");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
int __cdecl cxx_decode_constant_member_pointer(SdsNodeCandidate **expression_slot, SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate **member, int *member_offset, int *virtual_offset) __asm__("FUN_0045c9a9");

int __cdecl cxx_decode_constant_member_pointer(SdsNodeCandidate **expression_slot, SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate **member, int *member_offset, int *virtual_offset)
{
    *member = nullptr;
    SdsNodeCandidate *expression = *expression_slot;
    if (expression->opcode == 8) {
        *member_offset = (int)expression->value_or_left_1c;
        *virtual_offset = 0;
        return 1;
    }
    if (expression->opcode == 12) {
        *member = cxx_resolve_member_pointer_constant(expression, owner, member_offset, virtual_offset);
        return 1;
    }
    if (expression->opcode == 25) {
        SdsNodeCandidate *operand = (SdsNodeCandidate *)expression->value_or_left_1c;
        if (operand->opcode == 12) {
            *member = cxx_resolve_member_pointer_constant(operand, owner, member_offset, virtual_offset);
            copy_words8((unsigned int *)&operand->type_header, (const unsigned int *)&expression->type_header);
            *expression_slot = operand;
            return 1;
        }
    }
    return 0;
}
