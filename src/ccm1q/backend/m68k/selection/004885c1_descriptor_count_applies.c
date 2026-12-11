/* 004885c1 descriptor_count_applies (READ: ccm_set_descriptor_count/tosssym: no flag 2, or an argument count) */
#include "ccm1q_raw.h"
int __cdecl descriptor_count_applies(unsigned int flags_04) __asm__("FUN_004885c1");

int __cdecl descriptor_count_applies(unsigned int flags_04)
{
  return (flags_04 & 2) == 0 || (flags_04 & 0x1FFFC) != 0;
}
