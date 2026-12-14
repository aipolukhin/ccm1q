#ifndef CCM1Q_EXPRESSION_EVALUATION_H
#define CCM1Q_EXPRESSION_EVALUATION_H

#include "../compiler_records.h"

int eval_en(SdsExpression *tree);
int opt_recur(SdsSourceFlowBlock *block, SdsAction *action, SdsExpression *call);
SdsExpression *convert_argument_to_formal(const SdsExpression *formal, SdsExpression *argument);

void remove_tail_recursion(SdsSourceFlowBlock *entry, SdsSourceFlowBlock *exit_block);

int is_reference_expression(const SdsExpression *node);

#endif
