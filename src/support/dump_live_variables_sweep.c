/* Print live variables for each 32-bit group of the block sets. */
#include "compiler_abi.h"
extern int lib_printf(const char *, ...);
extern unsigned int __cdecl bitmap_group_word(const SdsBitmapChunk *, unsigned int);
extern unsigned int membership_set_bits;
unsigned int __cdecl dump_live_variables_sweep(const SdsSourceFlowBlock *first_block, int sweep);

unsigned int __cdecl dump_live_variables_sweep(const SdsSourceFlowBlock *first_block, int sweep)
{
    lib_printf("\n\n****************\nPass %d - LV analysis\n****************\n", sweep);
    const unsigned int group_count = (membership_set_bits >> 5) + 1;
    for (unsigned int group = 0; group < group_count; ++group) {
        lib_printf("\nGroup %ld of %ld:\n", (long)group + 1, (long)group_count);
        lib_printf("\t                  IN          OUT         DEF         USE\n");
        lib_printf("\t               ========    ========    ========    ========\n");
        unsigned int next_unindexed_block = 0;
        for (const SdsSourceFlowBlock *block = first_block; block; block = block->next) {
            const unsigned int block_index = block->dominator_index == (unsigned int)-1
                ? next_unindexed_block++ : block->dominator_index;
            const unsigned int use_word = bitmap_group_word(block->live_gen, group);
            const unsigned int def_word = bitmap_group_word(block->live_kill, group);
            const unsigned int out_word = bitmap_group_word(block->live_out, group);
            const unsigned int in_word = bitmap_group_word(block->live_in, group);
            lib_printf("\tBlock %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n", block_index, in_word, out_word, def_word, use_word);
        }
    }
    return group_count;
}
