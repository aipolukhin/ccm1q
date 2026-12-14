#ifndef CCM1Q_M68K_SELECTION_H
#define CCM1Q_M68K_SELECTION_H

#include "../compiler_records.h"

/* A deferred match supplies the rule and operand to materialize. */
extern SdsExpression *backend_pending_node;
extern SdsInstructionRule *backend_pending_rule;
extern SdsMatchScore backend_pending_score;
extern SdsExpression *backend_auxiliary_node;
extern SdsInstructionRule *backend_auxiliary_rule;
extern SdsMatchScore backend_auxiliary_score;
extern char *backend_auxiliary_operand_text;

int crunch(SdsExpression *node, SdsInstructionRule *rule, int request_flags,
           int *jump_pair, int context_opcode, SdsExpression *const *context_operand_slot);

int test_bit_field(SdsExpression *test_node, int crunch_flags);
int assign_bit_field(SdsExpression *assignment);

unsigned int get_instruction_rule_mode(void);
int set_instruction_rule_mode(int mode);

void select_access_mode_rules(int use_volatile_rules);
void select_bit_operation_rules(int use_volatile_rules);
void select_assignment_operand_rules(int use_volatile_rules);
void select_bit_test_rules(int use_volatile_rules);
void select_bit_clear_rules(int use_volatile_rules);
void select_bit_set_rules(int use_volatile_rules);
void select_bit_toggle_rules(int use_volatile_rules);
void select_zero_assignment_rules(int use_volatile_rules);

#endif
