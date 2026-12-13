#include "compiler_abi.h"
extern int __cdecl block_ordinal(int);
extern unsigned int block_set_bits;
extern unsigned int __cdecl padded_size_b(int);
extern int block_ordinal_count;
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_and(unsigned int *, int *);
extern int __cdecl bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
int __cdecl find_dominators(unsigned int *first_block);

int __cdecl find_dominators(unsigned int *first_block)
{
  int predecessor_index;
  int predecessor_count;
  SdsBitmapChunk *block_set;
  unsigned int bit_index;
  int **chunk;
  SdsBitmapChunk *previous_set;
  int changed;
  unsigned int *numbered;
  unsigned int *initialized;
  unsigned int *swept;

  for ( numbered = first_block; numbered; numbered = (unsigned int *)*numbered )
    numbered[15] = block_ordinal((int)numbered);
  block_set_bits = padded_size_b(block_ordinal_count);
  for ( initialized = first_block; initialized; initialized = (unsigned int *)*initialized )
  {
    initialized[22] = 0;
    if ( initialized[24] && (*((unsigned char *)initialized + 5) & 2) != 0 )
    {
      if ( (*((unsigned char *)initialized + 6) & 4) != 0 )
      {
        initialized[23] = bv_new(block_set_bits, 0);
        bv_set((SdsBitmapChunk *)initialized[23], initialized[15], 1);
        bv_set((SdsBitmapChunk *)initialized[23], first_block[15], 1);
      }
      else
      {
        initialized[23] = bv_new(block_set_bits, 1);
      }
    }
    else
    {
      initialized[23] = bv_new(block_set_bits, 0);
      bv_set((SdsBitmapChunk *)initialized[23], initialized[15], 1);
    }
  }
  previous_set = bv_new(block_set_bits, 0);
  do
  {
    changed = 0;
    for ( swept = first_block; swept; swept = (unsigned int *)*swept )
    {
      if ( swept[24] && (*((unsigned char *)swept + 5) & 2) != 0 )
      {
        bit_index = swept[15];
        block_set = (SdsBitmapChunk *)swept[23];
        if ( !changed )
          bv_cpy(previous_set, block_set);
        for ( chunk = (int **)swept[24]; chunk; chunk = (int **)*chunk )
        {
          predecessor_count = *((unsigned short *)chunk + 2);
          for ( predecessor_index = 0; predecessor_index < predecessor_count; ++predecessor_index )
            bv_and(block_set, (int *)chunk[predecessor_index + 2][23]);
        }
        bv_set(block_set, bit_index, 1);
        if ( !changed )
          changed = bv_cmp(previous_set, block_set);
      }
    }
  }
  while ( changed );
  return free_bitmap(previous_set);
}
