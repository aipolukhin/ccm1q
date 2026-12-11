/* 0040aa91 find_last_block_action_of_kind (READ: IDA. Finds the last action of the requested kind in the current compiler block. Offset 0x14 supplies the tail and offset 0x10 the list head.) */
/* IDA 0040aa91. The first word of the block extension at +0x14 is the last action. The search walks backward
 * from it until a matching action kind. */
#include "ccm1q_raw.h"

extern SdsCompilerBlockCandidate *current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *__cdecl find_last_block_action_of_kind(int action_kind) __asm__("FUN_0040aa91");

SdsCompilerActionCandidate *__cdecl find_last_block_action_of_kind(int action_kind)
{
    /* The pointer at block offset 0x14 is the tail of the action list. */
    SdsCompilerActionCandidate *last =
        *(SdsCompilerActionCandidate **)&current_block->unknown_14[0];
    if (!last || last->kind_15 == action_kind)
        return last;

    SdsCompilerActionCandidate *match = nullptr;
    for (SdsCompilerActionCandidate *action = current_block->action_list_10;
         action; action = action->next) {
        if (action->kind_15 == action_kind)
            match = action;
    }
    return match;
}
