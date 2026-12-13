/* A newly allocated expression starts with a cleared +0x18 word. Parsing can reuse its low byte
 * for declarator qualifiers. */
#include "ccm1q_types.h"
/* Initialize the node header and leave the remaining storage for the caller. */


extern void *dat_node_pool;
extern void *__cdecl ccm1q_allocate_node(void *, ccm1q_i16)
;
ccm1q_expression_view **__cdecl ccm1q_node_allocate(ccm1q_expression_view **)
;
ccm1q_expression_view **__cdecl ccm1q_node_allocate(ccm1q_expression_view **output)
{
    ccm1q_expression_view *node;
    *output = (ccm1q_expression_view *)ccm1q_allocate_node(dat_node_pool, 48);
    node = *output;
    node->flags = 0;
    node->source_or_rewrite = 0;
    node->pending_effects = 0;
    node->subexpression_occurrence = 0;
    node->source_use = 0;
    return output;
}
