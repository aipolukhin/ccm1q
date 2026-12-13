/* Test whether the resulting expression can be kept as a constant leaf. */
#include "compiler_abi.h"
#include "compiler_operators.h"

int __cdecl fold_constant_node(const SdsExpression *node);

int __cdecl fold_constant_node(const SdsExpression *node)
{
    enum { CONSTANT = 8, VARIABLE = 9, SYMBOL = 12, PC_RELATIVE_SYMBOL = 13 };
    if (!node || !(backend_opcode_class_flags[(signed char)node->opcode] & EXPR_CLASS_LEAF))
        return 0;
    if (node->opcode == CONSTANT)
        return !(node->flags & 8);
    return node->opcode == VARIABLE || node->opcode == SYMBOL || node->opcode == PC_RELATIVE_SYMBOL;
}
