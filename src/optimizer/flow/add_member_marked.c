/* Mark the block and append it to the loop's member chunks. */
#include "compiler_abi.h"

extern unsigned int *__cdecl add_member(int loop_address, int block_address, char member_flags);
int __cdecl add_member_marked(int loop_address, int block_address, char member_flags);

int __cdecl add_member_marked(int loop_address, int block_address, char member_flags)
{
    SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
    block->flags |= 0x400u;
    return (int)add_member(loop_address, block_address, member_flags);
}
