/* Test whether the assignment takes a call result that requires memory. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "instruction_rules.h"
#include "type_queries.h"
#include "record_copy.h"

extern char backend_opcode_class_flags[98];
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int backend_type_class(SdsTypeHeader *type_header);
int assigns_memory_result(int assignment_address)
{
    const SdsExpression *assignment = (const SdsExpression *)assignment_address;
    int assignment_opcode = (signed char)assignment->opcode;
    const SdsExpression *call = assignment->right_operand;
    if (assignment_opcode != EXPR_ASSIGN)
        return 0;

    int call_opcode = (signed char)call->opcode;
    if (!(backend_opcode_class_flags[call_opcode] & EXPR_CLASS_CALL))
        return 0;

    const SdsExpression *callee = call_opcode == EXPR_CALL_NO_ARGUMENTS
        ? call->left_operand : call->right_operand;
    SdsTypeHeader callee_type;
    SdsTypeHeader result_type;
    copy_type_header(&callee_type, &callee->type_header);
    ccm_header_base_step(&callee_type, &result_type);
    if (header_is_void((unsigned char *)&result_type))
        return 0;

    int type_class = backend_type_class(&result_type);
    int requires_nonregister_path;
    backend_select_result_rule(type_class, &requires_nonregister_path);
    return requires_nonregister_path != 0;
}
