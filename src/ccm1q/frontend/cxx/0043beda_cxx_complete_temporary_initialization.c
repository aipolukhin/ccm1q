/* 0043beda cxx_complete_temporary_initialization (READ: IDA. Sequences initialization, the optional destructor guard assignment, and the value of the temporary.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_temporary_companion(const SdsNominalRecordCandidate *temporary) __asm__("FUN_0043cee3");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");

SdsNodeCandidate *__cdecl cxx_complete_temporary_initialization(SdsNominalRecordCandidate *temporary, SdsNodeCandidate *initialization) __asm__("FUN_0043beda");

SdsNodeCandidate *__cdecl cxx_complete_temporary_initialization(
        SdsNominalRecordCandidate *temporary, SdsNodeCandidate *initialization)
{
    SdsNominalRecordCandidate *lifetime_guard = cxx_find_temporary_companion(temporary);
    if (lifetime_guard) {
        /* Arm the destructor guard only after the initialization has succeeded. */
        SdsNodeCandidate *one = make_int_constant(1u);
        SdsNodeCandidate *guard_symbol = make_variable_node((int)lifetime_guard);
        SdsNodeCandidate *guard_lvalue = make_indirection(guard_symbol);
        SdsNodeCandidate *arm_guard = make_assignment(51, guard_lvalue, one);
        initialization = ccm1q_construct_49_50(49, initialization, arm_guard);
    }

    SdsNodeCandidate *temporary_symbol = make_variable_node((int)temporary);
    SdsNodeCandidate *temporary_value = make_indirection(temporary_symbol);
    return ccm1q_construct_49_50(49, initialization, temporary_value);
}
