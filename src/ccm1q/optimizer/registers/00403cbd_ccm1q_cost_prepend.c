/* 00403cbd. Insert a binding at the head of the cost list and retarget the previous head's
 * backlink. */
#include "ccm1q_types.h"
/* Physical link prefix only: next at +00, backlink address at +14.
 * Unknown bytes +04..+13 are untouched. A backlink stores the address of
 * a predecessor's zero-offset next cell, identical to its object address. */
typedef struct ccm1q_cost_link_prefix {
    struct ccm1q_cost_link_prefix *next_00;
    ccm1q_u8 unknown_04[16];
    struct ccm1q_cost_link_prefix **backlink_14;
} ccm1q_cost_link_prefix;
typedef char ccm1q_backlink_offset[(__builtin_offsetof(ccm1q_cost_link_prefix,backlink_14)==20)?1:-1];
extern ccm1q_cost_link_prefix *ccm1q_cost_head __asm__("DAT_004b7094");
ccm1q_cost_link_prefix *__cdecl ccm1q_cost_prepend(ccm1q_cost_link_prefix *, ccm1q_cost_link_prefix **) __asm__("FUN_00403cbd");
ccm1q_cost_link_prefix *__cdecl ccm1q_cost_prepend(ccm1q_cost_link_prefix *link, ccm1q_cost_link_prefix **slot)
{
    link->backlink_14 = slot;
    if (slot) {
        link->next_00 = *slot;
        if (*slot)
            (*slot)->backlink_14 = &link->next_00;
        *slot = link;
    } else {
        link->next_00 = ccm1q_cost_head;
        if (ccm1q_cost_head)
            ccm1q_cost_head->backlink_14 = &link->next_00;
        ccm1q_cost_head = link;
    }
    return link;
}
