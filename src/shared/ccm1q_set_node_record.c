/* Mark a node-backed jump record and keep the direct payload when traversal is
 * unnecessary. */
#include "ccm1q_types.h"
/* Test the whole node for a descendant with opcode 32. */


ccm1q_u32 has_side_effects(const void *);
ccm1q_u32 ccm1q_node_contains32(const void *);
void *copy_expression_tree(const void *);

void ccm1q_record_existing(void *);
void *ccm1q_set_node_record(void *, const void *);
void *ccm1q_set_node_record(void *input, const void *node)
{
    ccm1q_u8 *record = (ccm1q_u8 *)input;
    if (has_side_effects(node) || ccm1q_node_contains32(node)) {
        ccm1q_record_existing(input);
    } else {
        record[36] = 7;
        *(ccm1q_u32 *)(record + 4) |= 8;
        *(ccm1q_u32 *)(record + 44) = 0;
        *(ccm1q_u32 *)(record + 48) = (ccm1q_u32)copy_expression_tree(node);
    }
    return input;
}
