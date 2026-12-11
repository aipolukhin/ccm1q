/* 0040ac04 leave_block_scope (READ: current_block_scope DAT_004be878 moved to its +0 word when it has one; with the flag advance_counter) */
#include "ccm1q_raw.h"
extern int current_block_scope __asm__("DAT_004be878");
extern int advance_counter(void) __asm__("FUN_0047b2c6");
int __cdecl leave_block_scope(int advance) __asm__("FUN_0040ac04");

int __cdecl leave_block_scope(int advance)
{
  int result; // eax

  result = current_block_scope;
  if ( *(_DWORD *)current_block_scope )
  {
    result = *(_DWORD *)current_block_scope;
    current_block_scope = *(_DWORD *)current_block_scope;
  }
  if ( advance )
    return advance_counter();
  return result;
}
