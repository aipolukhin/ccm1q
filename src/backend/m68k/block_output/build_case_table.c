#include "compiler_abi.h"
#include "memory_options.h"
#include "switch_strategy.h"

int poll_break(void);
extern int poll_break_counter;
void lib_qsort(void *base, size_t count, size_t entry_size,
               _CoreCrtNonSecureSearchSortCompareFunction compare);
int vfree(char *, unsigned int);
extern SdsVirtualPool *block_part_pool;

int build_case_table(const SdsSourceFlowBlock *switch_block, SdsSourceBranchTable *cases)
{
  copy_block_list(cases->targets, &cases->sorted_targets, &cases->sorted_tail, 0);
  cases->sorted_minimum = cases->maximum;
  cases->sorted_maximum = cases->minimum;
  cases->sorted_case_count = 0;
  cases->sorted_signed_minimum = cases->signed_maximum;
  cases->sorted_signed_maximum = cases->signed_minimum;
  cases->sorted_case_bits = 0;
  cases->sorted_delta_bits = 0;

  unsigned int width_mask = ~0u;
  unsigned int sign_bit = 1u << 31;
  if (cases->case_width == 8) {
    width_mask = 0xffu;
    sign_bit = 1u << 7;
  } else if (cases->case_width == 16) {
    width_mask = 0xffffu;
    sign_bit = 1u << 15;
  }

  /* Keep the sorted output when releasing the scratch copies. */
  SdsSwitchCaseChunk *scratch_mark;
  SdsSwitchCaseChunk *scratch_head;
  SdsSwitchCaseChunk *scratch_tail;
  allocate_block128(&scratch_mark);
  copy_block_list(cases->targets, &scratch_head, &scratch_tail, 1);
  for (SdsSwitchCaseChunk *chunk = scratch_head; chunk; chunk = chunk->next) {
    if ((unsigned int)++poll_break_counter >= 10)
      poll_break();
    lib_qsort(chunk->entries, chunk->count, sizeof(chunk->entries[0]), compare_case_values);
  }

  /* Each scratch chunk is sorted from largest to smallest. Merge from
     their tails, skipping cases that lead to the default branch. */
  SdsSwitchCaseChunk *output = cases->sorted_targets;
  for (;;) {
    SdsSwitchCaseChunk *chosen = 0;
    unsigned int least = cases->maximum;
    for (SdsSwitchCaseChunk *chunk = scratch_head; chunk; chunk = chunk->next) {
      while (chunk->count &&
             chunk->entries[chunk->count - 1].target_block == switch_block->branch_target)
        --chunk->count;
      if (chunk->count) {
        unsigned int value = chunk->entries[chunk->count - 1].value;
        if (value <= least) {
          least = value;
          chosen = chunk;
        }
      }
    }
    if (!chosen)
      break;

    if (output->count == SDS_SWITCH_CASES_PER_CHUNK) {
      output = output->next;
      output->count = 0;
    }
    output->entries[output->count++] = chosen->entries[--chosen->count];

    ++cases->sorted_case_count;
    if (cases->sorted_minimum > least)
      cases->sorted_minimum = least;
    if (cases->sorted_maximum < least)
      cases->sorted_maximum = least;
    unsigned int signed_bits = least & width_mask;
    if (signed_bits & sign_bit)
      signed_bits |= ~width_mask;
    int signed_value = (int)signed_bits;
    if (cases->sorted_signed_minimum > signed_value)
      cases->sorted_signed_minimum = signed_value;
    if (cases->sorted_signed_maximum < signed_value)
      cases->sorted_signed_maximum = signed_value;
    cases->sorted_case_bits |= least;
    cases->sorted_delta_bits |= least - cases->sorted_minimum;
  }
  if (output)
    output->next = 0;
  return vfree((char *)block_part_pool, (unsigned int)scratch_mark);
}
