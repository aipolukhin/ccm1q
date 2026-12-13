/* Prepare the current block's jump record and attach the direct node payload when both
 * tests allow it. */
#include "ccm1q_types.h"
/* Test the whole node for a descendant with opcode 32. */


ccm1q_u32 has_side_effects(const void *);
ccm1q_u32 ccm1q_node_contains32(const void *);
void *copy_expression_tree(const void *);

extern void *current_block;
void ccm1q_prepare_record(void *, ccm1q_i32);
ccm1q_u32 ccm1q_prepare_node_record(void *, const void *);
ccm1q_u32 ccm1q_prepare_node_record(void *input, const void *node)
{
    ccm1q_u8 *record = (ccm1q_u8 *)current_block;
    ccm1q_u32 result;
    ccm1q_prepare_record(input, 0);
    result = has_side_effects(node);
    if (!result) {
        result = ccm1q_node_contains32(node);
        if (!result) {
            record[36] = 7;
            result = (ccm1q_u32)copy_expression_tree(node);
            *(ccm1q_u32 *)(record + 48) = result;
        }
    }
    return result;
}
