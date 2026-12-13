#include "compiler_abi.h"

short select_fpu_assign_rules(void);
unsigned int *copy_fpu_conversion_rules(void);
unsigned int *select_fpu_assign_tables(void)
{
  select_fpu_assign_rules();
  return copy_fpu_conversion_rules();
}
