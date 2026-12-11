/* 0042977c node_allocate (READ: a 48-byte node from the node pool (bufd_ptrs), five fields cleared) */
/* IDA 0042977c. A newly allocated expression starts with a cleared +0x18 word. Parsing can reuse its low byte
 * for declarator qualifiers. */
#include "ccm1q_types.h"
/* Hex-Rays 0042977c, confirmed against raw PE32 instructions.
 * Allocate 48 bytes and initialize only the five fields this constructor writes.
 * The remaining bytes retain allocator state; no zero-fill is inferred. */
extern void *DAT_004a2b28 __asm__("DAT_004a2b28");
extern void *__cdecl ccm1q_allocate_node(void *, ccm1q_i16)
    __asm__("FUN_0048ed0d");
ccm1q_node_candidate **__cdecl ccm1q_node_allocate(ccm1q_node_candidate **)
    __asm__("FUN_0042977c");
ccm1q_node_candidate **__cdecl ccm1q_node_allocate(ccm1q_node_candidate **output)
{
    ccm1q_node_candidate *node;
    *output = (ccm1q_node_candidate *)ccm1q_allocate_node(DAT_004a2b28, 48);
    node = *output;
    node->flags_08 = 0;
    node->source_or_rewrite_0c = 0;
    node->pending_effects_10 = 0;
    node->unknown_18 = 0;
    node->source_use_14 = 0;
    return output;
}
