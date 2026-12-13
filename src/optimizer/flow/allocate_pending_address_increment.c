/* Allocate a pending increment from the node pool. */
#include "compiler_abi.h"
#include "memory_options.h"
#include "address_increments.h"

extern SdsVirtualPool *node_pool;
SdsPendingAddressIncrement **allocate_pending_address_increment(SdsPendingAddressIncrement **slot)
{
  *slot = (SdsPendingAddressIncrement *)bufd_ptrs(node_pool, sizeof(**slot));
  return slot;
}
