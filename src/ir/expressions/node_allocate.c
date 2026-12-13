/* Allocate an expression and clear its bookkeeping fields. */
#include "ccm1q_types.h"
#include "memory_options.h"

extern SdsVirtualPool *node_pool;

ccm1q_expression_view **node_allocate(ccm1q_expression_view **output)
{
    ccm1q_expression_view *node = (ccm1q_expression_view *)bufd_ptrs(node_pool, sizeof(*node));
    *output = node;
    node->flags = 0;
    node->source_or_rewrite = 0;
    node->pending_effects = 0;
    node->subexpression_occurrence = 0;
    node->source_use = 0;
    return output;
}
