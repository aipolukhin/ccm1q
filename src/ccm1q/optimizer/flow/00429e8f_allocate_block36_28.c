/* 00429e8f. Allocate a pending increment from the node pool. */
#include "ccm1q_raw.h"
#include "address_increments.h"

extern _DWORD __cdecl bufd_ptrs(void *pool, int bytes) __asm__("FUN_0048ed0d");
extern void *node_pool __asm__("DAT_004a2b28");
SdsPendingAddressIncrement **__cdecl allocate_block36_28(SdsPendingAddressIncrement **slot) __asm__("FUN_00429e8f");

SdsPendingAddressIncrement **__cdecl allocate_block36_28(SdsPendingAddressIncrement **slot)
{
  *slot = (SdsPendingAddressIncrement *)bufd_ptrs(node_pool, sizeof(**slot));
  return slot;
}
