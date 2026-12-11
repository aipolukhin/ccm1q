/* 004919b3 resize_virtual_pool_options (READ: IDA 004919b3–00491b1a: reduces buffers and sets or grows the three pool dimensions. All three callers discard EAX.) */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern SdsVirtualPoolOptions *virtual_pool_options __asm__("PTR_DAT_004b59c0");
extern SdsVirtualPoolOptions fixed_virtual_pool_options[] __asm__("DAT_004a2bc8");
void __cdecl resize_virtual_pool_options(int exponent) __asm__("FUN_004919b3");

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
