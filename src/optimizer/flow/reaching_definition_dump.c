/* Print the block and statement reaching-definition sets. */
#include "compiler_abi.h"
#include "flow_lists.h"

int lib_printf(const char *, ...);
unsigned int bitmap_group_word(const SdsBitmapChunk *, unsigned int);
extern unsigned int definition_set_bits;

/* Print reaching definitions for each 32-bit group of the block sets. */
void dump_reaching_definitions_sweep(const SdsSourceFlowBlock *first_block, int sweep)
{
  lib_printf("\n\n****************\nPass %d - RD analysis\n****************\n", sweep);
  const unsigned int group_count = (definition_set_bits >> 5) + 1;
  for (unsigned int group = 0; group < group_count; ++group) {
    lib_printf("\nGroup %ld of %ld:\n", (long)group + 1, (long)group_count);
    lib_printf("\t                  IN          OUT         GEN         KILL\n");
    lib_printf("\t               ========    ========    ========    ========\n");
    unsigned int next_unindexed_block = 0;
    for (const SdsSourceFlowBlock *block = first_block; block; block = block->next) {
      const unsigned int block_index = block->dominator_index == (unsigned int)-1
        ? next_unindexed_block++ : block->dominator_index;
      const unsigned int kill_word = bitmap_group_word(block->killed_definitions, group);
      const unsigned int gen_word = bitmap_group_word(block->generated_definitions, group);
      const unsigned int out_word = bitmap_group_word(block->reaching_definitions_out, group);
      const unsigned int in_word = bitmap_group_word(block->reaching_definitions_in, group);
      lib_printf("\tBlock %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n", block_index, in_word, out_word, gen_word, kill_word);
    }
  }
}

/* Print reaching definitions for each 32-bit group of the block and action sets. */
void dump_reaching_definitions_actions(const SdsSourceFlowBlock *first_block)
{
  lib_printf("\n\n**********************\nAction Reaching Definitions\n***********************\n");
  const unsigned int group_count = (definition_set_bits >> 5) + 1;
  for (unsigned int group = 0; group < group_count; ++group) {
    lib_printf("\nGroup %ld of %ld:\n", (long)group + 1, (long)group_count);
    lib_printf("\t                   IN          OUT         GEN         KILL\n");
    lib_printf("\t                ========    ========    ========    ========\n");
    unsigned int next_unindexed_block = 0;
    unsigned int next_unindexed_action = 0;
    for (const SdsSourceFlowBlock *block = first_block; block; block = block->next) {
      const unsigned int block_index = block->dominator_index == (unsigned int)-1
        ? next_unindexed_block++ : block->dominator_index;
      const unsigned int kill_word = bitmap_group_word(block->killed_definitions, group);
      const unsigned int gen_word = bitmap_group_word(block->generated_definitions, group);
      const unsigned int out_word = bitmap_group_word(block->reaching_definitions_out, group);
      const unsigned int in_word = bitmap_group_word(block->reaching_definitions_in, group);
      lib_printf("    Block %4u:       0x%08X  0x%08X  0x%08X  0x%08X\n", block_index, in_word, out_word, gen_word, kill_word);
      for (const SdsSourceStatement *statement = block->first_statement;
        statement; statement = statement->next) {
        const unsigned int action_index = statement->statement_index == (unsigned int)-1
          ? next_unindexed_action++ : statement->statement_index;
        const unsigned int action_kill_word = bitmap_group_word(statement->killed_definitions, group);
        const unsigned int action_gen_word = bitmap_group_word(statement->generated_definitions, group);
        const unsigned int action_out_word = bitmap_group_word(statement->reaching_definitions_out, group);
        const unsigned int action_in_word = bitmap_group_word(statement->reaching_definitions_in, group);
        lib_printf("\tAction %4u:  0x%08X  0x%08X  0x%08X  0x%08X\n",
             action_index, action_in_word, action_out_word, action_gen_word, action_kill_word);
      }
    }
  }
}
