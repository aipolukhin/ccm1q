#include "compiler_abi.h"
#include "target_profile.h"

void select_fpu_test_rules(void);
void select_fpu_add_rules(void);
void select_fpu_subtract_rules(void);
void select_fpu_compare_rules(void);
void select_fpu_multiply_rules(void);
void select_fpu_divide_rules(void);
void select_fpu_negate_rules(void);
void select_fpu_extend_rules(void);
void select_fpu_push_rules(void);
void select_fpu_rule_tables(void)
{
  select_fpu_test_rules();
  select_fpu_add_rules();
  select_fpu_subtract_rules();
  select_fpu_compare_rules();
  select_fpu_multiply_rules();
  select_fpu_divide_rules();
  select_fpu_negate_rules();
  select_fpu_extend_rules();
  select_fpu_push_rules();
}
