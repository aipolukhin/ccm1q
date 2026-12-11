/* 0042eeb1 cxx_conditional_operands_are_void (READ: IDA. Test both operand headers for void, testing the second operand only if the first is void.) */
#include "ccm1q_raw.h"
extern BOOL __cdecl header_is_void(_BYTE *header_bytes) __asm__("FUN_00485a2e");
BOOL __cdecl cxx_conditional_operands_are_void(SdsNodeCandidate **left, SdsNodeCandidate **right) __asm__("FUN_0042eeb1");

BOOL __cdecl cxx_conditional_operands_are_void(SdsNodeCandidate **left, SdsNodeCandidate **right)
{
    BOOL left_is_void = header_is_void((_BYTE *)&(*left)->type_header);
    return left_is_void ? header_is_void((_BYTE *)&(*right)->type_header) : left_is_void;
}
