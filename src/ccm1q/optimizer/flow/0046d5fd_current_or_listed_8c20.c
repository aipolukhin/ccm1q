/* 0046d5fd current_or_listed_8c20 (READ: the current flow block or a block with the active loop membership) */
#include "ccm1q_raw.h"
extern int current_flow_block_address __asm__("DAT_004b8c28");
extern int __cdecl list_contains(_DWORD *membership, int block_address) __asm__("FUN_00453dc3");
extern int active_loop_membership_address __asm__("DAT_004b8c20");
BOOL __cdecl current_or_listed_8c20(int block_address) __asm__("FUN_0046d5fd");

BOOL __cdecl current_or_listed_8c20(int block_address)
{
  return block_address == current_flow_block_address || list_contains((_DWORD *)active_loop_membership_address, block_address);
}
