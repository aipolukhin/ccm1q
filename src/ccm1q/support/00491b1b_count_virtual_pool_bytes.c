/* 00491b1b count_virtual_pool_bytes (READ: IDA 00491b1b–00491b95: sums bytes and per-entry overhead for the six-byte pool records.) */
#include "ccm1q_raw.h"
#include "memory_options.h"
int __cdecl count_virtual_pool_bytes(const SdsVirtualPoolOptions *pools) __asm__("FUN_00491b1b");

int __cdecl count_virtual_pool_bytes(const SdsVirtualPoolOptions *pools)
{
  unsigned int bytes = 0;

  for (; pools->block_size; ++pools)
  {
    bytes += (pools->block_size + 10u) * pools->buffers_per_set * pools->set_count
             + 10u * pools->set_count + 4u * pools->buffers_per_set + 68u;
  }
  return (int)bytes;
}
