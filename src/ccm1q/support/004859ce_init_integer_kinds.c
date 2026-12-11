/* 004859ce init_integer_kinds (READ: the 16 integer kind flags DAT_004bb8b0 cleared, then kinds 2, 3, 4, 5, 9, 11 set) */
#include "ccm1q_raw.h"
extern char integer_kinds[] __asm__("DAT_004bb8b0");
extern char ccm1q_ref_004bb8b2 __asm__("DAT_004bb8b2");
extern char ccm1q_ref_004bb8b3 __asm__("DAT_004bb8b3");
extern char ccm1q_ref_004bb8b4 __asm__("DAT_004bb8b4");
extern char ccm1q_ref_004bb8b5 __asm__("DAT_004bb8b5");
extern char ccm1q_ref_004bb8bb __asm__("DAT_004bb8bb");
extern char ccm1q_ref_004bb8b9 __asm__("DAT_004bb8b9");
int init_integer_kinds() __asm__("FUN_004859ce");

int init_integer_kinds()
{
  int result; // eax
  int i; // [esp+Ch] [ebp-4h]

  for ( i = 0; i <= 15; ++i )
  {
    result = i;
    integer_kinds[i] = 0;
  }
  ccm1q_ref_004bb8b2 = 1;
  ccm1q_ref_004bb8b3 = 1;
  ccm1q_ref_004bb8b4 = 1;
  ccm1q_ref_004bb8b5 = 1;
  ccm1q_ref_004bb8bb = 1;
  ccm1q_ref_004bb8b9 = 1;
  return result;
}
