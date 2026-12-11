/* 0047a160 previous_chunk_iterator (READ: the iterator before the one given (index one less; the previous entry of its chunk, or the last entry of the chunk before through make_chunk_iterator). Restored in Phase 3 (cascade of emit_binary_tree).) */
#include "ccm1q_raw.h"
extern unsigned int *__cdecl make_chunk_iterator(unsigned int *, unsigned int, unsigned int) __asm__("FUN_0047a241");
unsigned int *__cdecl previous_chunk_iterator(unsigned int *previous_iterator, _DWORD *iterator) __asm__("FUN_0047a160");

unsigned int *__cdecl previous_chunk_iterator(unsigned int *previous_iterator, _DWORD *iterator)
{
  unsigned int *made_iterator; // eax
  unsigned int made_buffer[4]; // [esp+Ch] [ebp-20h] BYREF
  unsigned int index_before; // [esp+1Ch] [ebp-10h]
  unsigned int chunk; // [esp+20h] [ebp-Ch]
  int relative_before; // [esp+24h] [ebp-8h]
  unsigned int owner; // [esp+28h] [ebp-4h]

  index_before = *iterator - 1;
  if ( iterator[2] )
  {
    relative_before = iterator[2] - 1;
    chunk = iterator[1];
    owner = iterator[3];
    *previous_iterator = index_before;
    previous_iterator[1] = chunk;
    previous_iterator[2] = relative_before;
    previous_iterator[3] = owner;
  }
  else
  {
    made_iterator = make_chunk_iterator(made_buffer, iterator[3], index_before);
    *previous_iterator = *made_iterator;
    previous_iterator[1] = made_iterator[1];
    previous_iterator[2] = made_iterator[2];
    previous_iterator[3] = made_iterator[3];
  }
  return previous_iterator;
}
