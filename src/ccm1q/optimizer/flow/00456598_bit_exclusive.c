/* 00456598 bit_exclusive (READ: a bitmap without the bit disjoint from another) */
#include "ccm1q_raw.h"
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
extern int __cdecl bv_and_any(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_00410f74");
int __cdecl bit_exclusive(int source_block, unsigned int bit_index, int target_block) __asm__("FUN_00456598");

int __cdecl bit_exclusive(int source_block, unsigned int bit_index, int target_block)
{
  SdsBitmapChunkCandidate *destination; // [esp+Ch] [ebp-4h]

  if ( !*(_DWORD *)(source_block + 84) )
    return 0;
  destination = bv_new(definition_set_bits, 0);
  bv_cpy(destination, *(const SdsBitmapChunkCandidate **)(source_block + 84));
  bv_set(destination, bit_index, 0);
  if ( bv_and_any(destination, *(const SdsBitmapChunkCandidate **)(target_block + 100)) )
  {
    free_bitmap(destination);
    return 0;
  }
  else
  {
    free_bitmap(destination);
    return 1;
  }
}
