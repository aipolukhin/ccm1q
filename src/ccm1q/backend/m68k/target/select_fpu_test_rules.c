#include "compiler_abi.h"
extern char *test_rules_6;
extern char ftst_s_test_rule;
extern char *test_rules_7;
extern char ftst_d_test_rule;
extern int test_rules_8;
extern char ftst_x_test_rule;
void select_fpu_test_rules();

void select_fpu_test_rules()
{
  test_rules_6 = &ftst_s_test_rule;
  test_rules_7 = &ftst_d_test_rule;
  test_rules_8 = (int)&ftst_x_test_rule;
}
