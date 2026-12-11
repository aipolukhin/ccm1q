/* 004501e1 jump_pair_second_label (READ: crunch: a jump pair's second label id, made on first use) */
#include "ccm1q_raw.h"
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
int __cdecl jump_pair_second_label(int jump_pair) __asm__("FUN_004501e1");

int __cdecl jump_pair_second_label(int jump_pair)
{
  if ( !*(_DWORD *)(jump_pair + 4) )
    *(_DWORD *)(jump_pair + 4) = ccm_new_internal_name_id();
  return *(_DWORD *)(jump_pair + 4);
}
