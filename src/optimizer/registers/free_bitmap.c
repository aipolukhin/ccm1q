#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *bitmap_pool;
int free_bitmap(SdsBitmapChunk *bitmap)
{
  return vfree(bitmap_pool, (unsigned int)bitmap);
}
