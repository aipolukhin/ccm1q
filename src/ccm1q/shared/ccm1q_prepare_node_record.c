/* Prepare the current block's jump record and attach the direct node payload when both
 * tests allow it. */
#include "ccm1q_types.h"
/* Test the whole node for a descendant with opcode 32. */


extern ccm1q_u32 __cdecl ccm1q_node_test(const void *);
extern ccm1q_u32 __cdecl ccm1q_node_contains32(const void *);
extern void *__cdecl ccm1q_node_payload(const void *);

extern void *ccm1q_selected_record;
extern void __cdecl ccm1q_prepare_record(void *, ccm1q_i32);
ccm1q_u32 __cdecl ccm1q_prepare_node_record(void *, const void *);
ccm1q_u32 __cdecl ccm1q_prepare_node_record(void *input, const void *node)
{
    ccm1q_u8 *record = (ccm1q_u8 *)ccm1q_selected_record;
    ccm1q_u32 result;
    ccm1q_prepare_record(input, 0);
    result = ccm1q_node_test(node);
    if (!result) {
        result = ccm1q_node_contains32(node);
        if (!result) {
            record[36] = 7;
            result = (ccm1q_u32)ccm1q_node_payload(node);
            *(ccm1q_u32 *)(record + 48) = result;
        }
    }
    return result;
}
