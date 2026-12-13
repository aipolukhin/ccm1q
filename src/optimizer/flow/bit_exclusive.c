#include "compiler_abi.h"
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
extern int __cdecl bv_and_any(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
int __cdecl bit_exclusive(int source_block, unsigned int bit_index, int target_block);

int __cdecl bit_exclusive(int source_block, unsigned int bit_index, int target_block)
{
  SdsBitmapChunk *destination;

  if ( !*(unsigned int *)(source_block + 84) )
    return 0;
  destination = bv_new(definition_set_bits, 0);
  bv_cpy(destination, *(const SdsBitmapChunk **)(source_block + 84));
  bv_set(destination, bit_index, 0);
  if ( bv_and_any(destination, *(const SdsBitmapChunk **)(target_block + 100)) )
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
