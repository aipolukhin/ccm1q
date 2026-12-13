#include "compiler_abi.h"
#include "switch_strategy.h"

int compare_case_values(const void *first, const void *second)
{
  const SdsSwitchCase *a = first;
  const SdsSwitchCase *b = second;
  unsigned int first_value = a->value;
  unsigned int second_value = b->value;
  return (first_value < second_value) - (first_value > second_value);
}
