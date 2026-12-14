#include "compiler_abi.h"

extern SdsInstructionRule *ftst_s_test_rule_slot;
extern SdsInstructionRule ftst_s_test_rule;
extern SdsInstructionRule *ftst_d_test_rule_slot;
extern SdsInstructionRule ftst_d_test_rule;
extern SdsInstructionRule *ftst_x_test_rule_slot;
extern SdsInstructionRule ftst_x_test_rule;
void select_fpu_test_rules(void)
{
  ftst_s_test_rule_slot = &ftst_s_test_rule;
  ftst_d_test_rule_slot = &ftst_d_test_rule;
  ftst_x_test_rule_slot = &ftst_x_test_rule;
}
