/* 00411636 free_bitmap (READ: vfree of a bitmap into DAT_004a2b4c) */
#include "ccm1q_raw.h"
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *ccm1q_ref_004a2b4c __asm__("DAT_004a2b4c");
int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");

int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap)
{
  return vfree((char *)ccm1q_ref_004a2b4c, (unsigned int)bitmap);
}
