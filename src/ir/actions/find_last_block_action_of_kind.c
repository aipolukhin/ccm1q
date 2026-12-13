/* Finds the last action of the requested kind in the current compiler block. Offset 0x14 supplies the tail and offset 0x10 the list head. */
/* +0x14 is the last action. Return it if its kind matches;
 * otherwise scan the list from +0x10 to retain the last matching action. */
#include "compiler_abi.h"

extern SdsBasicBlock *current_block;
SdsAction *__cdecl find_last_block_action_of_kind(int action_kind);

SdsAction *__cdecl find_last_block_action_of_kind(int action_kind)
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
