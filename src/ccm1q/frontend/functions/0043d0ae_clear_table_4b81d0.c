/* 0043d0ae clear_table_4b81d0 (READ: the 256 words DAT_004b81d0 cleared, the value 255) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b81d0[256] __asm__("DAT_004b81d0");
int clear_table_4b81d0() __asm__("FUN_0043d0ae");

int clear_table_4b81d0()
{
  int result; // eax
  int i; // [esp+Ch] [ebp-4h]

  for ( i = 0; i < 256; ++i )
  {
    result = i;
    ccm1q_ref_004b81d0[i] = 0;
  }
  return result;
}
