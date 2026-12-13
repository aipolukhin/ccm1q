#include "compiler_abi.h"
#include "memory_options.h"
extern SdsVirtualPoolOptions *virtual_pool_options;
extern SdsVirtualPoolOptions fixed_virtual_pool_options[];
void __cdecl resize_virtual_pool_options(int exponent);

void __cdecl resize_virtual_pool_options(int exponent)
{
  SdsVirtualPoolOptions *pool = virtual_pool_options;

  /* The fixed table selected by -MM or -M0 is shared unchanged. */
  if (pool == fixed_virtual_pool_options)
    return;

  for (; pool->block_size; ++pool)
  {
    if (!exponent)
    {
      if (pool->buffers_per_set >= 4)
        pool->buffers_per_set >>= 1;
      else if (pool->set_count >= 4)
        pool->set_count >>= 1;
    }
    else
    {
      int factor = 0;

      for (int remaining = exponent; remaining; --remaining)
      {
        /* Grow block size, set count and buffers in turn, subject to vopen limits. */
        if (factor == 0 && pool->block_size < 0x4000u)
          pool->block_size *= 2;
        else if (factor != 2 && pool->set_count < 0x40u)
          pool->set_count *= 2;
        else if (pool->buffers_per_set < 0x4000u)
          pool->buffers_per_set *= 2;
        if (++factor > 2)
          factor = 0;
      }
    }
  }
}
