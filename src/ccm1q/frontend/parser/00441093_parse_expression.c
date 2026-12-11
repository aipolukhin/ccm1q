/* 00441093. Parse a full expression starting at the lowest precedence. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

extern ccm1q_node_candidate *__cdecl parse_nested(int minimum_priority, int parse_flags)
    CCM1Q_ELF_LABEL(FUN_00440ca1);
ccm1q_node_candidate *__cdecl parse_expression(int parse_flags) CCM1Q_ELF_LABEL(FUN_00441093);

ccm1q_node_candidate *__cdecl parse_expression(int parse_flags)
{
    return parse_nested(0, parse_flags);
}
