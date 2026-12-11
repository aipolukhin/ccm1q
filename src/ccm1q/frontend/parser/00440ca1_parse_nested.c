/* 00440ca1. Parse at the requested precedence, then apply any pending indirection. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

extern ccm1q_node_candidate *__cdecl parse_operator(
    int minimum_priority, int parse_flags, ccm1q_u8 *pending_indirection) CCM1Q_ELF_LABEL(FUN_00440cf0);
extern ccm1q_node_candidate *__cdecl make_indirection(ccm1q_node_candidate *node)
    CCM1Q_ELF_LABEL(FUN_0048b806);
ccm1q_node_candidate *__cdecl parse_nested(int minimum_priority, int parse_flags) CCM1Q_ELF_LABEL(FUN_00440ca1);

ccm1q_node_candidate *__cdecl parse_nested(int minimum_priority, int parse_flags)
{
    /* parse_operator supplies the flag in the first byte of this slot. */
    ccm1q_u8 pending_indirection[4];
    ccm1q_node_candidate *node = parse_operator(minimum_priority, parse_flags, pending_indirection);
    if (pending_indirection[0])
        node = make_indirection(node);
    return node;
}
