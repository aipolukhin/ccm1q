/* 00453c13. Mark the block and append it to the loop's member chunks. */
#include "ccm1q_raw.h"

extern _DWORD *__cdecl add_member(int loop_address, int block_address, char member_flags) __asm__("FUN_00453c3c");
int __cdecl add_member_marked(int loop_address, int block_address, char member_flags) __asm__("FUN_00453c13");

int __cdecl add_member_marked(int loop_address, int block_address, char member_flags)
{
    SdsSourceFlowBlockCandidate *block = (SdsSourceFlowBlockCandidate *)block_address;
    block->flags_04 |= 0x400u;
    return (int)add_member(loop_address, block_address, member_flags);
}
