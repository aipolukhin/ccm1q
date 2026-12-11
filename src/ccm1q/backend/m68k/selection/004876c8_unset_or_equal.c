/* 004876c8 unset_or_equal (READ: types_assignable: either side 0 or both the same) */
#include "ccm1q_raw.h"
BOOL __cdecl unset_or_equal(int left_value, int right_value) __asm__("FUN_004876c8");

BOOL __cdecl unset_or_equal(int left_value, int right_value)
{
  return !left_value || !right_value || right_value == left_value;
}
