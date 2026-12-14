#include "bitmap.h"
#include "memory_options.h"

extern SdsVirtualPool *bitmap_pool;

SdsBitmapChunk **allocate_bitmap(SdsBitmapChunk **slot, unsigned int words)
{
  *slot = (SdsBitmapChunk *)bufd_ptrs(bitmap_pool, sizeof(SdsBitmapChunk) + words * sizeof(unsigned int));
  return slot;
}
