#include "compiler_abi.h"
extern int vfree(char *, unsigned int);
extern void *bitmap_pool;
int free_bitmap(SdsBitmapChunk *bitmap)
{
  return vfree((char *)bitmap_pool, (unsigned int)bitmap);
}
