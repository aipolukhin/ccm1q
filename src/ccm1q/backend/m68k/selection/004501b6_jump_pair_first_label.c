/* 004501b6 jump_pair_first_label (READ: crunch: a jump pair's first label id, made on first use) */
#include "ccm1q_raw.h"
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
int __cdecl jump_pair_first_label(int jump_pair) __asm__("FUN_004501b6");

int __cdecl jump_pair_first_label(int jump_pair)
{
  if ( !*(_DWORD *)jump_pair )
    *(_DWORD *)jump_pair = ccm_new_internal_name_id();
  return *(_DWORD *)jump_pair;
}
