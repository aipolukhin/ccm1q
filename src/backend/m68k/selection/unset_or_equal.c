#include "compiler_abi.h"

int unset_or_equal(int left_value, int right_value)
{
  return !left_value || !right_value || right_value == left_value;
}
