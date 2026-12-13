/* Allocate a pending increment from the node pool. */
#include "compiler_abi.h"
#include "address_increments.h"

extern unsigned int __cdecl bufd_ptrs(void *pool, int bytes);
extern void *node_pool;
SdsPendingAddressIncrement **__cdecl allocate_pending_address_increment(SdsPendingAddressIncrement **slot);

SdsPendingAddressIncrement **__cdecl allocate_pending_address_increment(SdsPendingAddressIncrement **slot)
{
  *slot = (SdsPendingAddressIncrement *)bufd_ptrs(node_pool, sizeof(**slot));
  return slot;
}
