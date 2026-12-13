#include "compiler_abi.h"
extern char *test_value_rules_14;
extern char ftst_x_test_value_rule;
extern char *test_value_rules_15;
extern char ftst_s_test_value_rule;
extern int test_value_rules_16;
extern char ftst_d_test_value_rule;
extern int test_value_rules_17;
extern char fcmp_x_test_value_rule;
extern int test_value_rules_18;
extern char fcmp_s_immediate_test_value_rule;
extern int test_value_rules_19;
extern char fcmp_s_test_value_rule;
extern int test_value_rules_20;
extern char fcmp_d_test_value_rule;
void select_fpu_compare_rules();

void select_fpu_compare_rules()
{
  test_value_rules_14 = &ftst_x_test_value_rule;
  test_value_rules_15 = &ftst_s_test_value_rule;
  test_value_rules_16 = (int)&ftst_d_test_value_rule;
  test_value_rules_17 = (int)&fcmp_x_test_value_rule;
  test_value_rules_18 = (int)&fcmp_s_immediate_test_value_rule;
  test_value_rules_19 = (int)&fcmp_s_test_value_rule;
  test_value_rules_20 = (int)&fcmp_d_test_value_rule;
}
