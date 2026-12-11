/* 00408cb8. Mark a node-backed jump record and keep the direct payload when traversal is
 * unnecessary. */
#include "ccm1q_types.h"
/* 420dbc was falsely assigned the CRT iswcntrl(wint_t) prototype.
 * Actual x86 forwards the complete Node address to tree traversal with
 * opcode32. The existing COFF label is retained; no 16-bit truncation. */
extern ccm1q_u32 __cdecl ccm1q_node_test(const void *) __asm__("FUN_0040b7cf");
extern ccm1q_u32 __cdecl ccm1q_node_contains32(const void *) __asm__("_iswcntrl");
extern void *__cdecl ccm1q_node_payload(const void *) __asm__("FUN_00421931");

extern void __cdecl ccm1q_record_existing(void *) __asm__("FUN_00408c84");
void *__cdecl ccm1q_set_node_record(void *, const void *) __asm__("FUN_00408cb8");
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
