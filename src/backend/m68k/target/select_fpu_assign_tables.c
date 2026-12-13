#include "compiler_abi.h"
extern short select_fpu_assign_rules();
extern unsigned int *copy_fpu_conversion_rules();
unsigned int *select_fpu_assign_tables();

unsigned int *select_fpu_assign_tables()
{
  select_fpu_assign_rules();
  return copy_fpu_conversion_rules();
}
