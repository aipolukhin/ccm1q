/* 0045591a invariants_over_loops (READ: the loop tree walked children first (+8), loop_invariants, then siblings (+4)) */
#include "ccm1q_raw.h"
extern int __cdecl loop_invariants(int) __asm__("FUN_00455959");
void __cdecl invariants_over_loops(int loop_record) __asm__("FUN_0045591a");

void __cdecl invariants_over_loops(int loop_record)
{
  if ( loop_record )
  {
    invariants_over_loops(*(_DWORD *)(loop_record + 8));
    loop_invariants(loop_record);
    invariants_over_loops(*(_DWORD *)(loop_record + 4));
  }
}
