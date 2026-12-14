#include "compiler_abi.h"

extern SdsInstructionRule *ftst_x_test_value_rule_slot;
extern SdsInstructionRule ftst_x_test_value_rule;
extern SdsInstructionRule *ftst_s_test_value_rule_slot;
extern SdsInstructionRule ftst_s_test_value_rule;
extern SdsInstructionRule *ftst_d_test_value_rule_slot;
extern SdsInstructionRule ftst_d_test_value_rule;
extern SdsInstructionRule *fcmp_x_test_value_rule_slot;
extern SdsInstructionRule fcmp_x_test_value_rule;
extern SdsInstructionRule *fcmp_s_immediate_test_value_rule_slot;
extern SdsInstructionRule fcmp_s_immediate_test_value_rule;
extern SdsInstructionRule *fcmp_s_test_value_rule_slot;
extern SdsInstructionRule fcmp_s_test_value_rule;
extern SdsInstructionRule *fcmp_d_test_value_rule_slot;
extern SdsInstructionRule fcmp_d_test_value_rule;
void select_fpu_compare_rules(void)
{
  ftst_x_test_value_rule_slot = &ftst_x_test_value_rule;
  ftst_s_test_value_rule_slot = &ftst_s_test_value_rule;
  ftst_d_test_value_rule_slot = &ftst_d_test_value_rule;
  fcmp_x_test_value_rule_slot = &fcmp_x_test_value_rule;
  fcmp_s_immediate_test_value_rule_slot = &fcmp_s_immediate_test_value_rule;
  fcmp_s_test_value_rule_slot = &fcmp_s_test_value_rule;
  fcmp_d_test_value_rule_slot = &fcmp_d_test_value_rule;
}
