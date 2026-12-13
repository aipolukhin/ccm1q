#include "compiler_abi.h"
extern void select_fpu_test_rules();
extern void select_fpu_add_rules();
extern void select_fpu_subtract_rules();
extern void select_fpu_compare_rules();
extern void select_fpu_multiply_rules();
extern void select_fpu_divide_rules();
extern void select_fpu_negate_rules();
extern void select_fpu_extend_rules();
extern void select_fpu_push_rules();
void select_fpu_rule_tables();

void select_fpu_rule_tables()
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
