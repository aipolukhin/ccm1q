#include "compiler_abi.h"
#include "memory_options.h"

int vfree(char *, unsigned int);
extern SdsVirtualPool *bitmap_pool;
int free_bitmap(SdsBitmapChunk *bitmap)
{
  return vfree((char *)bitmap_pool, (unsigned int)bitmap);
}
