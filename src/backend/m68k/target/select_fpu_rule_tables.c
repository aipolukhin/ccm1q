#include "compiler_abi.h"

void select_fpu_test_rules();
void select_fpu_add_rules();
void select_fpu_subtract_rules();
void select_fpu_compare_rules();
void select_fpu_multiply_rules();
void select_fpu_divide_rules();
void select_fpu_negate_rules();
void select_fpu_extend_rules();
void select_fpu_push_rules();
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
