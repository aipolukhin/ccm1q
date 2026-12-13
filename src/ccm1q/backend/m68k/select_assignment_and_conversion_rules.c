#include "compiler_abi.h"
#include "target_profile.h"
extern void select_bit_field_assignment_rules();
extern void select_bit_field_conversion_rules();
extern void select_signed_byte_float_conversion_rules();
void select_assignment_and_conversion_rules();

void select_assignment_and_conversion_rules()
{
  if ( target_profile.cpu_flags & M68K_CPU_BIT_FIELD )
  {
    select_bit_field_assignment_rules();
    select_bit_field_conversion_rules();
  }
  if ( (target_profile.cpu_flags & M68K_CPU_ENHANCED_BYTE_RULES) != 0 )
    select_signed_byte_float_conversion_rules();
}
