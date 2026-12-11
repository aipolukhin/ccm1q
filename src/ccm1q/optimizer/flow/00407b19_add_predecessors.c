/* 00407b19 add_predecessors (READ: a block's predecessor count (+8) += n) */
#include "ccm1q_raw.h"
int __cdecl add_predecessors(int block, int delta) __asm__("FUN_00407b19");

int __cdecl add_predecessors(int block, int delta)
{
  *(_DWORD *)(block + 8) += delta;
  return *(_DWORD *)(block + 8);
}
