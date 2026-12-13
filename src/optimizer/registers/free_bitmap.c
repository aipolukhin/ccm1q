#include "compiler_abi.h"
extern int __cdecl vfree(char *, unsigned int);
extern void *bitmap_pool;
int __cdecl free_bitmap(SdsBitmapChunk *bitmap);

int __cdecl free_bitmap(SdsBitmapChunk *bitmap)
{
  return vfree((char *)bitmap_pool, (unsigned int)bitmap);
}
