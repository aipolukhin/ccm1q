/* 00441450 clear_float_constants (READ: the float constant lists (4-byte, other) emptied (begin_unit), the value 0) */
#include "ccm1q_raw.h"
extern int float_constants_8 __asm__("DAT_004b85d4");
extern int float_constants_4 __asm__("DAT_004b85d0");
int clear_float_constants() __asm__("FUN_00441450");

int clear_float_constants()
{
  float_constants_8 = 0;
  float_constants_4 = 0;
  return 0;
}
