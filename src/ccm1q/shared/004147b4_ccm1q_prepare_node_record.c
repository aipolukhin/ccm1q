/* 004147b4. Prepare the current block's jump record and attach the direct node payload when both
 * tests allow it. */
#include "ccm1q_types.h"
/* 420dbc was falsely assigned the CRT iswcntrl(wint_t) prototype.
 * Actual x86 forwards the complete Node address to tree traversal with
 * opcode32. The existing COFF label is retained; no 16-bit truncation. */
extern ccm1q_u32 __cdecl ccm1q_node_test(const void *) __asm__("FUN_0040b7cf");
extern ccm1q_u32 __cdecl ccm1q_node_contains32(const void *) __asm__("_iswcntrl");
extern void *__cdecl ccm1q_node_payload(const void *) __asm__("FUN_00421931");

extern void *ccm1q_selected_record __asm__("DAT_004bd66c");
extern void __cdecl ccm1q_prepare_record(void *, ccm1q_i32) __asm__("FUN_0041471c");
ccm1q_u32 __cdecl ccm1q_prepare_node_record(void *, const void *) __asm__("FUN_004147b4");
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
