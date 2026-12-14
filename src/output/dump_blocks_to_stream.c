/* Print block headers, actions, and flattened switch targets. */
#include "compiler_abi.h"
#include "ir_action_codes.h"

int lib_fprintf(FILE *, const char *, ...);
int print_hex_word(FILE *, int);
int dump_block_action(FILE *, const SdsAction *, const SdsBasicBlock *);
int dump_blocks_to_stream(FILE *, const SdsBasicBlock *);

int dump_blocks_to_stream(FILE *stream, const SdsBasicBlock *first_block)
{
    lib_fprintf(stream, "----------\n");
    for (const SdsBasicBlock *block = first_block; block; block = block->next) {
        const SdsSourceFlowBlock *flow = (const SdsSourceFlowBlock *)block;
        print_hex_word(stream, (int)block);
        lib_fprintf(stream, ":\tFlags: 0x%04.4x\n\t\t", block->flags);
        if (flow->dominator_index == (unsigned int)-1)
            lib_fprintf(stream, "Seq = %ld", (long)flow->block_number);
        else
            lib_fprintf(stream, "Index = %ld", (long)flow->dominator_index);
        lib_fprintf(stream, ", Branchers = %2d, br_type = 0x%02.2x, dest = ",
                    (int)block->incoming_branches, (unsigned int)block->branch_kind);
        print_hex_word(stream, (int)block->target_block);
        lib_fprintf(stream, "\n");
        for (const SdsAction *action = block->first_action; action; action = action->next)
            dump_block_action(stream, action, block);
        if (block->branch_kind == SDS_BRANCH_SWITCH) {
            lib_fprintf(stream, "\tSwitch Branch Points: ");
            print_hex_word(stream, (int)block);
            lib_fprintf(stream, ", default dest: ");
            print_hex_word(stream, (int)block->target_block);
            lib_fprintf(stream, "\n");
            for (const SdsSwitchCaseChunk *chunk = flow->case_table->targets;
                 chunk; chunk = chunk->next) {
                for (unsigned int i = 0; i < chunk->count; ++i) {
                    const SdsSwitchCase *target = &chunk->entries[i];
                    lib_fprintf(stream, "\t\tValue: 0x%08lx, Dest: ", (unsigned long)(unsigned int)target->value);
                    print_hex_word(stream, (int)target->target);
                    lib_fprintf(stream, "\n");
                }
            }
        }
    }
    return 0;
}
