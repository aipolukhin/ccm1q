/* 0043e1fe. Test whether the resulting expression can be kept as a constant leaf. */
#include "ccm1q_raw.h"

extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
BOOL __cdecl fold_constant_node(const SdsNodeCandidate *node) __asm__("FUN_0043e1fe");

BOOL __cdecl fold_constant_node(const SdsNodeCandidate *node)
{
    enum { CONSTANT = 8, VARIABLE = 9, SYMBOL = 12, PC_RELATIVE_SYMBOL = 13 };
    if (!node || !(backend_opcode_class_flags[(signed char)node->opcode] & 0x10))
        return 0;
    if (node->opcode == CONSTANT)
        return !(node->flags_candidate & 8);
    return node->opcode == VARIABLE || node->opcode == SYMBOL || node->opcode == PC_RELATIVE_SYMBOL;
}
