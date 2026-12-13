#include "compiler_abi.h"
#include "options_file.h"
#include "switch_cost.h"

extern const SdsSwitchCostRow shift_cost_rows[];
int backend_type_size_bytes(SdsTypeHeader *type_header);
unsigned int narrow_shifted_width(unsigned int bits, unsigned int width, int shift);

int choose_narrow_shift(SdsSourceFlowBlock *block, unsigned int *time,
                        unsigned int *space, const SdsSwitchCostRow **cost_row,
                        int sorted, SdsSwitchNarrowing *narrowing)
{
  const SdsSourceBranchTable *cases = block->case_table;
  const SdsSwitchCostRow *cost = &shift_cost_rows[backend_type_size_bytes(&block->branch_expression->type_header) / 2];
  unsigned int threshold = compiler_options.code_size_preference
                         ? cost->narrow_size_threshold : cost->narrow_time_threshold;
  unsigned int count = sorted ? cases->sorted_case_count : cases->case_count;

  *cost_row = cost;
  *narrowing = (SdsSwitchNarrowing){0};
  if (count >= threshold) {
    unsigned int bits = sorted ? cases->sorted_case_bits : cases->combined_case_bits;
    int alignment = sorted ? cases->sorted_case_alignment : cases->case_alignment;
    int selector_width = cases->selector_width;
    int unshifted_width = (char)narrow_shifted_width(bits, selector_width, 0);
    int shifted_width = (char)narrow_shifted_width(bits, selector_width, alignment);
    int width = unshifted_width;

    if (shifted_width < unshifted_width && shifted_width < selector_width) {
      width = shifted_width;
      narrowing->shift = alignment;
    }
    if (width < selector_width) {
      narrowing->entry_bytes = width == 8 ? 1 : 2;
      narrowing->limit = width == 8 ? 256 : 65536;
    }
  }

  if (narrowing->shift) {
    const SdsSwitchCost *shift_cost = narrowing->shift <= 8 || narrowing->shift == 16 || narrowing->shift >= 24
                                    ? &cost->short_shift : &cost->long_shift;
    *space += shift_cost->space;
    *time += shift_cost->time;
  }
  if (narrowing->limit) {
    *space += cost->key.space;
    *time += cost->key.time;
    *cost_row = &shift_cost_rows[narrowing->entry_bytes - 1];
  }
  return narrowing->shift;
}
