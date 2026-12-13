#include "compiler_abi.h"
#include "target_profile.h"
extern int select_bit_field_test_rule(void);
extern int select_long_multiply_assign_rules(void);
extern int select_long_divide_assign_rules(void);
extern int select_long_remainder_assign_rules(void);
extern int select_byte_extension_rule(void);
extern int select_condition_value_extension_rule(void);
extern int select_fpu_condition_value_extension_rule(void);
extern int select_divide_assign_alternative(void);
extern int select_remainder_assign_alternative(void);
extern int select_fbcc_condition_rules(void);
short select_arithmetic_and_condition_rules();

short select_arithmetic_and_condition_rules()
{
  short result;

  if ( target_profile.cpu_flags & M68K_CPU_BIT_FIELD )
    select_bit_field_test_rule();
  if ( target_profile.cpu_flags & M68K_CPU_LONG_MULTIPLY_DIVIDE )
  {
    select_long_multiply_assign_rules();
    select_long_divide_assign_rules();
    select_long_remainder_assign_rules();
  }
  if ( (target_profile.cpu_flags & M68K_CPU_ENHANCED_BYTE_RULES) != 0 )
  {
    select_byte_extension_rule();
    select_condition_value_extension_rule();
    select_fpu_condition_value_extension_rule();
    select_divide_assign_alternative();
    select_remainder_assign_alternative();
  }
  result = (short)target_profile.instruction_features;
  if ( (target_profile.instruction_features & M68K_FPU_BRANCH) != 0 )
    return select_fbcc_condition_rules();
  return result;
}
