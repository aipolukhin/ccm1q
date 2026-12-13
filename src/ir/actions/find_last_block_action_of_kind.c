/* Find the last action of the requested kind in the current block. */
#include "compiler_abi.h"

extern SdsBasicBlock *current_block;
SdsAction *find_last_block_action_of_kind(int action_kind)
{
    SdsAction *last = current_block->last_action;
    if (!last || last->kind == action_kind)
        return last;

    SdsAction *match = 0;
    for (SdsAction *action = current_block->first_action;
         action; action = action->next) {
        if (action->kind == action_kind)
            match = action;
    }
    return match;
}
