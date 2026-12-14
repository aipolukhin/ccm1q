#include "instruction_rules.h"

short select_fpu_assign_rules(void);

void select_fpu_assign_tables(void)
{
  select_fpu_assign_rules();
  copy_fpu_conversion_rules();
}
