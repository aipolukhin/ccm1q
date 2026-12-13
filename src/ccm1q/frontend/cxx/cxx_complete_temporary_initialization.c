/* Sequences initialization, the optional destructor guard assignment, and the value of the temporary. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsSymbol *__cdecl cxx_find_temporary_companion(const SdsSymbol *temporary);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);

SdsExpression *__cdecl cxx_complete_temporary_initialization(SdsSymbol *temporary, SdsExpression *initialization);

SdsExpression *__cdecl cxx_complete_temporary_initialization(
        SdsSymbol *temporary, SdsExpression *initialization)
{
    SdsSymbol *lifetime_guard = cxx_find_temporary_companion(temporary);
    if (lifetime_guard) {
        /* Arm the destructor guard only after the initialization has succeeded. */
        SdsExpression *one = make_int_constant(1u);
        SdsExpression *guard_symbol = make_variable_node((int)lifetime_guard);
        SdsExpression *guard_lvalue = make_indirection(guard_symbol);
        SdsExpression *arm_guard = make_assignment(EXPR_ASSIGN, guard_lvalue, one);
        initialization = make_comma_expression(EXPR_COMMA, initialization, arm_guard);
    }

    SdsExpression *temporary_symbol = make_variable_node((int)temporary);
    SdsExpression *temporary_value = make_indirection(temporary_symbol);
    return make_comma_expression(EXPR_COMMA, initialization, temporary_value);
}
