/* 00453bd1. Add an unmarked block to the loop and the member work list. */
#include "ccm1q_raw.h"

extern int __cdecl add_member_marked(int loop_address, int block_address, char member_flags) __asm__("FUN_00453c13");
extern SdsSourceFlowBlockCandidate *member_worklist __asm__("DAT_004b8678");
int __cdecl add_member_listed(int loop_address, int block_address, int member_flags) __asm__("FUN_00453bd1");

int __cdecl add_member_listed(int loop_address, int block_address, int member_flags)
{
    SdsSourceFlowBlockCandidate *block = (SdsSourceFlowBlockCandidate *)block_address;
    if (!(block->flags_04 & 0x400))
    {
        add_member_marked(loop_address, block_address, (char)member_flags);
        block->worklist_next_84 = member_worklist;
        member_worklist = block;
    }
    return block_address;
}
