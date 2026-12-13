/* Test whether the assignment takes a call result that requires memory. */
#include "compiler_abi.h"

extern char backend_opcode_class_flags[98];
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl header_is_void(unsigned char *header_bytes);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);
int __cdecl assigns_memory_result(int assignment_address);

int __cdecl assigns_memory_result(int assignment_address)
{
    enum { ASSIGN = 51, DIRECT_CALL = 31, CALL_CLASS = 2 };
    const SdsExpression *assignment = (const SdsExpression *)assignment_address;
    int assignment_opcode = (signed char)assignment->opcode;
    const SdsExpression *call = (const SdsExpression *)assignment->high_word_or_right;
    if (assignment_opcode != ASSIGN)
        return 0;

    int call_opcode = (signed char)call->opcode;
    if (!(backend_opcode_class_flags[call_opcode] & CALL_CLASS))
        return 0;

    const SdsExpression *callee = (const SdsExpression *)(call_opcode == DIRECT_CALL
        ? call->value_or_left : call->high_word_or_right);
    SdsTypeHeader callee_type;
    SdsTypeHeader result_type;
    copy_words8((unsigned int *)&callee_type, (const unsigned int *)&callee->type_header);
    ccm_header_base_step(&callee_type, &result_type);
    if (header_is_void((unsigned char *)&result_type))
        return 0;

    int type_class = backend_type_class(&result_type);
    int requires_nonregister_path;
    backend_select_result_rule(type_class, &requires_nonregister_path);
    return requires_nonregister_path != 0;
}
