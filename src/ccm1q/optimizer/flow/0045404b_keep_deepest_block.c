/* 0045404b keep_deepest_block (READ: the deeper block kept at +0x88, flag 0x400 cleared) */
#include "ccm1q_raw.h"
int __cdecl keep_deepest_block(int block, int candidate_loop) __asm__("FUN_0045404b");

int __cdecl keep_deepest_block(int block, int candidate_loop)
{
  int result; // eax
  int current_loop; // [esp+Ch] [ebp-4h]

  *(_DWORD *)(block + 4) &= ~0x400u;
  current_loop = *(_DWORD *)(block + 136);
  if ( !current_loop
    || (result = *(_DWORD *)(block + 136), (signed __int32)*(_DWORD *)(current_loop + 20) < (signed __int32)*(_DWORD *)(candidate_loop + 20)) )
  {
    *(_DWORD *)(block + 136) = candidate_loop;
    return candidate_loop;
  }
  return result;
}
