#ifndef CCM1Q_M68K_SELECTION_H
#define CCM1Q_M68K_SELECTION_H

#include "host_scalar_types.h"
#include "../compiler_records.h"

/* The matcher publishes a direct expansion or a deferred operand. */
extern SdsMatchResult matched_operand;
extern SdsMatchResult matched_auxiliary_operand;

enum M68kSelectionFlags {
  M68K_SELECT_TEST_VALUE = 0x01,
  M68K_SELECT_AUXILIARY_OPERAND = 0x02,
  M68K_SELECT_OPERANDS_LOADED = 0x04,
  M68K_SELECT_DIRECT_TEST = 0x08,
  M68K_SELECT_KEEP_ASSIGNMENT = 0x10,
  M68K_MATCH_ALLOW_DESTRUCTIVE_OPERAND = 0x20,
  M68K_SELECT_REQUIRE_DIRECT_MATCH = 0x40,
  M68K_SELECT_TRY_NORMALIZATION = 0x100
};

int backend_match_operand_rule_list(SdsInstructionRule **records, SdsExpression *node,
                                    unsigned int operand_mask, int wanted_register,
                                    unsigned int flags);
void select_expression(SdsExpression *node, SdsInstructionRule *rule, int request_flags,
           int *jump_pair, int context_opcode, SdsExpression *const *context_operand_slot);
int emit_instruction(SdsInstructionRule **rule_list, SdsExpression *node,
         SdsInstructionRule *wanted_rule, unsigned int flags);
void prepare_expression_operands(SdsExpression *node);
extern SdsExpression *codegen_expression_root;

typedef void (*SdsTemporaryRegisterVisitor)(SdsExpression *node, int assignment_destination);
void ccm_walk_temporary_register_nodes(SdsExpression *node, SdsTemporaryRegisterVisitor visit_register,
                                       int assignment_destination);
void ccm_release_tree_registers(SdsExpression *tree);
void ccm_release_node_register(SdsExpression *node, int assignment_destination);
unsigned int ccm_release_register(int register_id);
void ccm_spill_if_conflicting(SdsExpression *node, int assignment_destination);
void backend_materialize_expression(SdsExpression *node, int mode);
int register_class_conversion(int first_type_class, int second_type_class);


SdsExpression *find_register_node(SdsExpression *tree, int wanted_register);
bool ccm_is_temporary_register_node(const SdsExpression *node);
bool operand_reusable(const SdsExpression *expression);
void strip_operators(SdsExpression *expression);
int test_bit_field(SdsExpression *test_node, int crunch_flags);
int assign_bit_field(SdsExpression *assignment);
int split_compound_assignment(SdsExpression *assignment);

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

int allocate_frame_slot(SdsTypeHeader *type, const char *home_name);
int register_class_fits(SdsTypeHeader *target_type, SdsExpression *node);

void backend_release_operand_text(char *text);
void invalidate_memory_class(int write_type_class);

#endif
