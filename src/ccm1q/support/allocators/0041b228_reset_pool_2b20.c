/* 0041b228 reset_pool_2b20 (READ: the pool DAT_004a2b20 freed (vfree) and a first 4-byte block taken (bufd_ptrs)) */
#include "ccm1q_raw.h"
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *ccm1q_ref_004a2b20 __asm__("DAT_004a2b20");
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
int reset_pool_2b20() __asm__("FUN_0041b228");

int reset_pool_2b20()
{
  vfree((char *)ccm1q_ref_004a2b20, 0);
  return bufd_ptrs(ccm1q_ref_004a2b20, 4);
}
