/* 0043a1c0 find_dominators (READ: phase "Finding Dominators": iterative bit-vector sets (bv_new/bv_cpy/bv_cmp)) */
#include "ccm1q_raw.h"
extern int __cdecl block_ordinal(int) __asm__("FUN_0044949d");
extern unsigned int block_set_bits __asm__("DAT_004bd63c");
extern unsigned int __cdecl padded_size_b(int) __asm__("FUN_00449b16");
extern int block_ordinal_count __asm__("DAT_004bd65c");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_and(_DWORD *, int *) __asm__("FUN_00410eb7");
extern int __cdecl bv_cmp(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_00411463");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
int __cdecl find_dominators(_DWORD *first_block) __asm__("FUN_0043a1c0");

int __cdecl find_dominators(_DWORD *first_block)
{
  int predecessor_index; // [esp+Ch] [ebp-28h]
  int predecessor_count; // [esp+10h] [ebp-24h]
  SdsBitmapChunkCandidate *block_set; // [esp+18h] [ebp-1Ch]
  unsigned int bit_index; // [esp+1Ch] [ebp-18h]
  int **chunk; // [esp+20h] [ebp-14h]
  SdsBitmapChunkCandidate *previous_set; // [esp+28h] [ebp-Ch]
  int changed; // [esp+2Ch] [ebp-8h]
  _DWORD *numbered; // [esp+30h] [ebp-4h]
  _DWORD *initialized; // [esp+30h] [ebp-4h]
  _DWORD *swept; // [esp+30h] [ebp-4h]

  for ( numbered = first_block; numbered; numbered = (_DWORD *)*numbered )
    numbered[15] = block_ordinal((int)numbered);
  block_set_bits = padded_size_b(block_ordinal_count);
  for ( initialized = first_block; initialized; initialized = (_DWORD *)*initialized )
  {
    initialized[22] = 0;
    if ( initialized[24] && (*((_BYTE *)initialized + 5) & 2) != 0 )
    {
      if ( (*((_BYTE *)initialized + 6) & 4) != 0 )
      {
        initialized[23] = bv_new(block_set_bits, 0);
        bv_set((SdsBitmapChunkCandidate *)initialized[23], initialized[15], 1);
        bv_set((SdsBitmapChunkCandidate *)initialized[23], first_block[15], 1);
      }
      else
      {
        initialized[23] = bv_new(block_set_bits, 1);
      }
    }
    else
    {
      initialized[23] = bv_new(block_set_bits, 0);
      bv_set((SdsBitmapChunkCandidate *)initialized[23], initialized[15], 1);
    }
  }
  previous_set = bv_new(block_set_bits, 0);
  do
  {
    changed = 0;
    for ( swept = first_block; swept; swept = (_DWORD *)*swept )
    {
      if ( swept[24] && (*((_BYTE *)swept + 5) & 2) != 0 )
      {
        bit_index = swept[15];
        block_set = (SdsBitmapChunkCandidate *)swept[23];
        if ( !changed )
          bv_cpy(previous_set, block_set);
        for ( chunk = (int **)swept[24]; chunk; chunk = (int **)*chunk )
        {
          predecessor_count = *((unsigned __int16 *)chunk + 2);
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
