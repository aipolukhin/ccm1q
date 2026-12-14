#ifndef CCM1Q_EXPRESSION_LISTING_H
#define CCM1Q_EXPRESSION_LISTING_H

#include "../compiler_records.h"

void side_expression(const SdsExpression *tree, int indent, FILE *stream);

int dump_expression_node(const SdsExpression *node);

#endif
