/* Allocate an expression and clear its bookkeeping fields. */
#include "ccm1q_types.h"
#include "memory_options.h"

extern SdsVirtualPool *node_pool;
void *ccm1q_allocate_node(void *pool, ccm1q_i16 bytes);

ccm1q_expression_view **ccm1q_node_allocate(ccm1q_expression_view **output)
{
    ccm1q_expression_view *node = ccm1q_allocate_node(node_pool, sizeof(*node));
    *output = node;
    node->flags = 0;
    node->source_or_rewrite = 0;
    node->pending_effects = 0;
    node->subexpression_occurrence = 0;
    node->source_use = 0;
    return output;
}
