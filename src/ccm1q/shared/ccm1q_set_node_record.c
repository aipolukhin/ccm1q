/* Mark a node-backed jump record and keep the direct payload when traversal is
 * unnecessary. */
#include "ccm1q_types.h"
/* Test the whole node for a descendant with opcode 32. */


extern ccm1q_u32 __cdecl ccm1q_node_test(const void *);
extern ccm1q_u32 __cdecl ccm1q_node_contains32(const void *);
extern void *__cdecl ccm1q_node_payload(const void *);

extern void __cdecl ccm1q_record_existing(void *);
void *__cdecl ccm1q_set_node_record(void *, const void *);
void *__cdecl ccm1q_set_node_record(void *input, const void *node)
{
    ccm1q_u8 *record = (ccm1q_u8 *)input;
    if (ccm1q_node_test(node) || ccm1q_node_contains32(node)) {
        ccm1q_record_existing(input);
    } else {
        record[36] = 7;
        *(ccm1q_u32 *)(record + 4) |= 8;
        *(ccm1q_u32 *)(record + 44) = 0;
        *(ccm1q_u32 *)(record + 48) = (ccm1q_u32)ccm1q_node_payload(node);
    }
    return input;
}
