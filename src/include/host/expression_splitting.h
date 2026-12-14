#ifndef CCM1Q_EXPRESSION_SPLITTING_H
#define CCM1Q_EXPRESSION_SPLITTING_H

#include "../compiler_records.h"

int remove_sides(SdsExpression *tree, SdsExpression **side_effects, int parent_opcode,
                 SdsExpression **assigned_slot);
SdsExpression *hoist_comma_effects(SdsSourceFlowBlock **block_slot, SdsExpression *tree, int parent_opcode);
SdsExpression *split_conditional_values(SdsSourceFlowBlock **block_slot, SdsAction *split_action,
                                       SdsExpression *tree, int parent_opcode, unsigned int *changed);
SdsSourceFlowBlock *split_argument_sequence(SdsSourceFlowBlock *block, SdsAction *split_action,
                                            SdsExpression *argument, int in_sequence);
int split_calls_in_tree(SdsSourceFlowBlock **block_slot, SdsAction *split_action, SdsExpression *tree);
int split_calls(SdsSourceFlowBlock *first_block);

int is_simple_address(const SdsExpression *node);

int arguments_include_class_copy(const SdsExpression *expression);
int float_classes_allowed(int left_type_class, int right_type_class);
SdsExpression *find_argument_sequence(SdsExpression *expression, unsigned char *conflict);

#endif
