/* 004848f7. Compare two backend expressions using the ordinary equivalence mode. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl expressions_equal(int, int, _DWORD) __asm__("FUN_00484919");
int __cdecl ccm_same_expression(int left_address, int right_address) __asm__("FUN_004848f7");

int __cdecl ccm_same_expression(int left_address, int right_address)
{
  return expressions_equal(left_address, right_address, 0);
}
