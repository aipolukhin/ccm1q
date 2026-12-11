/* 0045c910 cxx_stabilize_member_pointer_address (READ: IDA. Materializes a shared address once and overwrites the original node with the temporary reference.) */
#include "ccm1q_raw.h"
extern char opt_2f __asm__("DAT_004be66f");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression) __asm__("FUN_0042bee5");

SdsNodeCandidate *__cdecl cxx_stabilize_member_pointer_address(SdsNodeCandidate *address_expression, SdsNodeCandidate **sequence) __asm__("FUN_0045c910");

SdsNodeCandidate *__cdecl cxx_stabilize_member_pointer_address(SdsNodeCandidate *address_expression, SdsNodeCandidate **sequence)
{
    char saved_flag = opt_2f;
    opt_2f = 1;
    int needs_temporary = has_side_effects((int)address_expression);
    opt_2f = saved_flag;

    if (needs_temporary) {
        SdsNodeCandidate *temporary = make_temporary(&address_expression->type_header);
        SdsNodeCandidate *saved_address = backend_copy_expression_node(address_expression);
        SdsNodeCandidate *temporary_lvalue = copy_expression_tree(&temporary->type_header.kind_qualifiers);
        SdsNodeCandidate *assignment = make_assignment(51, temporary_lvalue, saved_address);
        append_expression_sequence(sequence, assignment);
        /* Replace the shared node so that both consumers read the same address. */
        _Static_assert(sizeof(*address_expression) == 0x30, "SDS expression node size");
        *address_expression = *temporary;
    }
    return address_expression;
}
