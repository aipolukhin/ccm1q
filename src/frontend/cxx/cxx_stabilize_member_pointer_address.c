/* Materializes a shared address once and overwrites the original node with the temporary reference. */
#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int __cdecl has_side_effects(int);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);

SdsExpression *__cdecl cxx_stabilize_member_pointer_address(SdsExpression *address_expression, SdsExpression **sequence);

SdsExpression *__cdecl cxx_stabilize_member_pointer_address(SdsExpression *address_expression, SdsExpression **sequence)
{
    char saved_flag = compiler_options.honor_volatile_qualifiers;
    compiler_options.honor_volatile_qualifiers = 1;
    int needs_temporary = has_side_effects((int)address_expression);
    compiler_options.honor_volatile_qualifiers = saved_flag;

    if (needs_temporary) {
        SdsExpression *temporary = make_temporary(&address_expression->type_header);
        SdsExpression *saved_address = backend_copy_expression_node(address_expression);
        SdsExpression *temporary_lvalue = copy_expression_tree(&temporary->type_header.kind_qualifiers);
        SdsExpression *assignment = make_assignment(EXPR_ASSIGN, temporary_lvalue, saved_address);
        append_expression_sequence(sequence, assignment);
        /* Replace the shared node so that both consumers read the same address. */
        _Static_assert(sizeof(*address_expression) == 0x30, "SDS expression node size");
        *address_expression = *temporary;
    }
    return address_expression;
}
