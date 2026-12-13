/* Append a block to the source-flow list and assign its ordinal. */
#include "ccm1q_types.h"
typedef struct ccm1q_flow_link_prefix {
    ccm1q_u8 flow_record_prefix[64];
    struct ccm1q_flow_link_prefix *previous;
    struct ccm1q_flow_link_prefix *next;
    ccm1q_u32 ordinal;
} ccm1q_flow_link_prefix;
typedef char ccm1q_flow_next_offset[(__builtin_offsetof(ccm1q_flow_link_prefix,next)==68)?1:-1];
extern ccm1q_flow_link_prefix *ccm1q_flow_head;
extern ccm1q_flow_link_prefix *ccm1q_flow_tail;
extern ccm1q_u32 ccm1q_flow_ordinal;
ccm1q_flow_link_prefix *__cdecl ccm1q_flow_append(ccm1q_flow_link_prefix *);
ccm1q_flow_link_prefix *__cdecl ccm1q_flow_append(ccm1q_flow_link_prefix *link)
{
    link->next = 0;
    link->previous = ccm1q_flow_tail;
    link->ordinal = ccm1q_flow_ordinal--;
    if (ccm1q_flow_tail)
        ccm1q_flow_tail->next = link;
    else
        ccm1q_flow_head = link;
    ccm1q_flow_tail = link;
    return link;
}
