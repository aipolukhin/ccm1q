#include "compiler_abi.h"

short select_fpu_assign_rules();
unsigned int *copy_fpu_conversion_rules();
unsigned int *select_fpu_assign_tables()
{
  select_fpu_assign_rules();
  return copy_fpu_conversion_rules();
}
