/* 0047a0e0 next_chunk_iterator (READ: the iterator after the one given (index one more; the next entry of its chunk, or the first of the next chunk)) */
#include "ccm1q_raw.h"
_DWORD *__cdecl next_chunk_iterator(_DWORD *next_iterator, _DWORD *iterator) __asm__("FUN_0047a0e0");

_DWORD *__cdecl next_chunk_iterator(_DWORD *next_iterator, _DWORD *iterator)
{
  int chunk; // [esp+10h] [ebp-Ch]
  unsigned int relative; // [esp+14h] [ebp-8h]
  int owner; // [esp+18h] [ebp-4h]

  relative = iterator[2] + 1;
  if ( *(_DWORD *)(iterator[1] + 4) > relative )
  {
    chunk = iterator[1];
  }
  else
  {
    chunk = *(_DWORD *)iterator[1];
    relative = 0;
  }
  owner = iterator[3];
  *next_iterator = *iterator + 1;
  next_iterator[1] = chunk;
  next_iterator[2] = relative;
  next_iterator[3] = owner;
  return next_iterator;
}
