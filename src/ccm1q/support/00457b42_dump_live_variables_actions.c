/* 00457b42. Print live variables for each 32-bit group of the block and action sets. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *, ...) __asm__("FID_conflict:_wprintf");
extern unsigned int __cdecl bitmap_group_word(const SdsBitmapChunkCandidate *, unsigned int) __asm__("FUN_00410c2e");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
unsigned int __cdecl dump_live_variables_actions(const SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_00457b42");

unsigned int __cdecl dump_live_variables_actions(const SdsSourceFlowBlockCandidate *first_block)
{
    lib_printf("\n\n**********************\nAction Live Variable\n***********************\n");
    const unsigned int group_count = (membership_set_bits >> 5) + 1;
    for (unsigned int group = 0; group < group_count; ++group) {
        lib_printf("\nGroup %ld of %ld:\n", (long)group + 1, (long)group_count);
        lib_printf("\t                   IN          OUT         DEF         USE\n");
        lib_printf("\t                ========    ========    ========    ========\n");
        unsigned int next_unindexed_block = 0;
        unsigned int next_unindexed_action = 0;
        for (const SdsSourceFlowBlockCandidate *block = first_block; block; block = block->next) {
            const unsigned int block_index = block->relation_index_3c == (unsigned int)-1
                ? next_unindexed_block++ : block->relation_index_3c;
            const unsigned int use_word = bitmap_group_word(block->secondary_mask_7c, group);
            const unsigned int def_word = bitmap_group_word(block->secondary_mask_80, group);
            const unsigned int out_word = bitmap_group_word(block->variable_out_78, group);
            const unsigned int in_word = bitmap_group_word(block->variable_in_74, group);
            lib_printf("    Block %4u:       0x%08X  0x%08X  0x%08X  0x%08X\n", block_index, in_word, out_word, def_word, use_word);
            for (const SdsSourceStatementCandidate *statement = block->statement_head_18;
                 statement; statement = statement->next_04) {
                const unsigned int action_index = statement->statement_index_18 == (unsigned int)-1
                    ? next_unindexed_action++ : statement->statement_index_18;
                const unsigned int action_use_word = bitmap_group_word(statement->secondary_mask_38, group);
                const unsigned int action_def_word = bitmap_group_word(statement->secondary_mask_3c, group);
                const unsigned int action_out_word = bitmap_group_word(statement->owner_membership_34, group);
                const unsigned int action_in_word = bitmap_group_word(statement->owner_membership_30, group);
                lib_printf("\tAction %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n",
                           action_index, action_in_word, action_out_word, action_def_word, action_use_word);
            }
        }
    }
    return group_count;
}
