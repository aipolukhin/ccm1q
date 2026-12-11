/* 00439719. Append a block to the source-flow list and assign its ordinal. */
#include "ccm1q_types.h"
/* Physical list prefix: previous+40,next+44,ordinal+48; no allocation
 * size or semantics for bytes00..3f are inferred. Original STORE439771
 * targets tail+44 directly, never the pointer value loaded from tail+44. */
typedef struct ccm1q_flow_link_prefix {
    ccm1q_u8 unknown_00[64];
    struct ccm1q_flow_link_prefix *previous_40;
    struct ccm1q_flow_link_prefix *next_44;
    ccm1q_u32 ordinal_48;
} ccm1q_flow_link_prefix;
typedef char ccm1q_flow_next_offset[(__builtin_offsetof(ccm1q_flow_link_prefix,next_44)==68)?1:-1];
extern ccm1q_flow_link_prefix *ccm1q_flow_head __asm__("DAT_004bdba0");
extern ccm1q_flow_link_prefix *ccm1q_flow_tail __asm__("DAT_004bdba4");
extern ccm1q_u32 ccm1q_flow_ordinal __asm__("DAT_004b81c0");
ccm1q_flow_link_prefix *__cdecl ccm1q_flow_append(ccm1q_flow_link_prefix *) __asm__("FUN_00439719");
ccm1q_flow_link_prefix *__cdecl ccm1q_flow_append(ccm1q_flow_link_prefix *link)
{
    link->next_44 = 0;
    link->previous_40 = ccm1q_flow_tail;
    link->ordinal_48 = ccm1q_flow_ordinal--;
    if (ccm1q_flow_tail)
        ccm1q_flow_tail->next_44 = link;
    else
        ccm1q_flow_head = link;
    ccm1q_flow_tail = link;
    return link;
}
