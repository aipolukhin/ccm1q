#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *bitmap_pool;
void free_bitmap(SdsBitmapChunk *bitmap)
{
  vfree(bitmap_pool, bitmap);
}
