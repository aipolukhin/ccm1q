/* Allocate an expression and clear its bookkeeping fields. */
#include "compiler_records.h"
#include "memory_options.h"
#include "expression_operands.h"

extern SdsVirtualPool *node_pool;

SdsExpression *allocate_expression(void)
{
    SdsExpression *node = (SdsExpression *)bufd_ptrs(node_pool, sizeof(*node));
    node->flags = 0;
    node->rewrite_owner = 0;
    node->pending_effects = 0;
    node->subexpression_occurrence = 0;
    node->source_use = 0;
    return node;
}
