/* 004720f0. Print block headers, actions, and flattened switch targets. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern int __cdecl print_hex_word(FILE *, int) __asm__("FUN_0048f251");
extern int __cdecl dump_block_action(FILE *, const SdsCompilerActionCandidate *, const SdsCompilerBlockCandidate *) __asm__("FUN_0047238a");
int __cdecl dump_blocks_to_stream(FILE *, const SdsCompilerBlockCandidate *) __asm__("FUN_004720f0");

/* The debug view continues past the common block prefix. */
typedef struct SdsBlockDumpView {
    SdsCompilerBlockCandidate block;
    unsigned int reserved_2c;
    SdsNodeCandidate *branch_expression;
    SdsSourceBranchTableCandidate *switch_table;
    long sequence;
    long index;
} SdsBlockDumpView;

typedef struct SdsDumpSwitchTarget {
    unsigned long value;
    const SdsCompilerBlockCandidate *destination;
} SdsDumpSwitchTarget;

typedef struct SdsDumpSwitchChunk {
    const struct SdsDumpSwitchChunk *next;
    unsigned int count;
    SdsDumpSwitchTarget entries[];
} SdsDumpSwitchChunk;

_Static_assert(__builtin_offsetof(SdsBlockDumpView, switch_table) == 0x34, "switch table offset");
_Static_assert(__builtin_offsetof(SdsBlockDumpView, index) == 0x3c, "debug block index offset");
_Static_assert(__builtin_offsetof(SdsDumpSwitchChunk, entries) == 8, "switch target array offset");

int __cdecl dump_blocks_to_stream(FILE *stream, const SdsCompilerBlockCandidate *first_block)
{
    lib_fprintf(stream, "----------\n");
    for (const SdsCompilerBlockCandidate *block = first_block; block; block = block->next) {
        const SdsBlockDumpView *view = (const SdsBlockDumpView *)block;
        print_hex_word(stream, (int)block);
        lib_fprintf(stream, ":\tFlags: 0x%04.4x\n\t\t", block->flags_04);
        if (view->index == -1)
            lib_fprintf(stream, "Seq = %ld", view->sequence);
        else
            lib_fprintf(stream, "Index = %ld", view->index);
        lib_fprintf(stream, ", Branchers = %2d, br_type = 0x%02.2x, dest = ",
                    (int)block->incoming_branches_08, (unsigned int)block->branch_kind_24);
        print_hex_word(stream, (int)block->target_block_28);
        lib_fprintf(stream, "\n");
        for (const SdsCompilerActionCandidate *action = block->action_list_10; action; action = action->next)
            dump_block_action(stream, action, block);
        if (block->branch_kind_24 == 5) {
            lib_fprintf(stream, "\tSwitch Branch Points: ");
            print_hex_word(stream, (int)block);
            lib_fprintf(stream, ", default dest: ");
            print_hex_word(stream, (int)block->target_block_28);
            lib_fprintf(stream, "\n");
            for (const SdsDumpSwitchChunk *chunk = (const SdsDumpSwitchChunk *)view->switch_table->targets_04;
                 chunk; chunk = chunk->next) {
                for (unsigned int i = 0; i < chunk->count; ++i) {
                    const SdsDumpSwitchTarget *target = &chunk->entries[i];
                    lib_fprintf(stream, "\t\tValue: 0x%08lx, Dest: ", target->value);
                    print_hex_word(stream, (int)target->destination);
                    lib_fprintf(stream, "\n");
                }
            }
        }
    }
    return 0;
}
