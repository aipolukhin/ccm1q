/* 0043da51. Test whether the assignment takes a call result that requires memory. */
#include "ccm1q_raw.h"

extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern BOOL __cdecl header_is_void(_BYTE *header_bytes) __asm__("FUN_00485a2e");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
int __cdecl assigns_memory_result(int assignment_address) __asm__("FUN_0043da51");

int __cdecl assigns_memory_result(int assignment_address)
{
    enum { ASSIGN = 51, DIRECT_CALL = 31, CALL_CLASS = 2 };
    const SdsNodeCandidate *assignment = (const SdsNodeCandidate *)assignment_address;
    int assignment_opcode = (signed char)assignment->opcode;
    const SdsNodeCandidate *call = (const SdsNodeCandidate *)assignment->value_hi_or_right_20;
    if (assignment_opcode != ASSIGN)
        return 0;

    int call_opcode = (signed char)call->opcode;
    if (!(backend_opcode_class_flags[call_opcode] & CALL_CLASS))
        return 0;

    const SdsNodeCandidate *callee = (const SdsNodeCandidate *)(call_opcode == DIRECT_CALL
        ? call->value_or_left_1c : call->value_hi_or_right_20);
    SdsTypeHeaderCandidate callee_type;
    SdsTypeHeaderCandidate result_type;
    copy_words8((unsigned int *)&callee_type, (const unsigned int *)&callee->type_header);
    ccm_header_base_step(&callee_type, &result_type);
    if (header_is_void((_BYTE *)&result_type))
        return 0;

    int type_class = backend_type_class(&result_type);
    int requires_nonregister_path;
    backend_select_result_rule(type_class, &requires_nonregister_path);
    return requires_nonregister_path != 0;
}
