/* Add an unmarked block to the loop and the member work list. */
#include "compiler_abi.h"

int add_member_marked(int loop_address, int block_address, char member_flags);
extern SdsSourceFlowBlock *loop_member_worklist;
int add_member_listed(int loop_address, int block_address, int member_flags)
{
    SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
    if (!(block->flags & 0x400))
    {
        add_member_marked(loop_address, block_address, (char)member_flags);
        block->worklist_next = loop_member_worklist;
        loop_member_worklist = block;
    }
    return block_address;
}
