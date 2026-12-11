/* 00480cfc select_fpu_rule_tables (READ: init_target_description, when target_cpu_flags & 2 (an FPU target option, e.g. 68881/68882): the FPU rules of nine parent rule lists (test, add, subtract, compare, multiply, divide, negate, extend, push) by its nine callees. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern void select_fpu_test_rules() __asm__("FUN_00480d34");
extern void select_fpu_add_rules() __asm__("FUN_00480d5d");
extern void select_fpu_subtract_rules() __asm__("FUN_00480d90");
extern void select_fpu_compare_rules() __asm__("FUN_00480dc3");
extern void select_fpu_multiply_rules() __asm__("FUN_00480e14");
extern void select_fpu_divide_rules() __asm__("FUN_00480e47");
extern void select_fpu_negate_rules() __asm__("FUN_00480e7a");
extern void select_fpu_extend_rules() __asm__("FUN_00480e99");
extern void select_fpu_push_rules() __asm__("FUN_00480eb8");
void select_fpu_rule_tables() __asm__("FUN_00480cfc");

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
