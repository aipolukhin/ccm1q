#include "compiler_abi.h"
#include "switch_cost.h"

extern const SdsSwitchCostRow shift_cost_rows[];
int backend_type_size_bytes(SdsTypeHeader *type_header);
int offset_pair_width(int first, int last, int base, int shift);
int first_minimum_of_five(int, int, int, int, int);

enum {
  OFFSET_UNSHIFTED = 1,
  OFFSET_UNSHIFTED_WITH_BASE,
  OFFSET_SHIFTED,
  OFFSET_SHIFT_THEN_SUBTRACT,
  OFFSET_SUBTRACT_THEN_SHIFT
};

int choose_offset_shift(SdsSourceFlowBlock *block, unsigned int *time,
                        unsigned int *space, const SdsSwitchCostRow **cost_row,
                        int use_signed_range, int fixed_shift, SdsSwitchOffset *offset)
{
  const SdsSourceBranchTable *cases = block->case_table;
  const SdsSwitchCostRow *cost = &shift_cost_rows[backend_type_size_bytes(&block->branch_expression->type_header) / 2];
  unsigned int first = use_signed_range ? (unsigned int)cases->sorted_signed_minimum : cases->sorted_minimum;
  unsigned int last = use_signed_range ? (unsigned int)cases->sorted_signed_maximum : cases->sorted_maximum;
  unsigned int key_alignment = cases->sorted_case_alignment;
  unsigned int delta_alignment = cases->sorted_delta_alignment;

  *cost_row = cost;
  *offset = (SdsSwitchOffset){.base = first, .span = last};

  if (fixed_shift) {
    if (key_alignment < delta_alignment
        || (use_signed_range && key_alignment == delta_alignment && (int)first < 0)) {
      offset->subtract_before_shift = 1;
      offset->shift = delta_alignment;
    } else {
      offset->shift = key_alignment;
    }
    offset->span -= first;
    if (offset->shift) {
      offset->span >>= offset->shift;
      if (!offset->subtract_before_shift)
        offset->base >>= offset->shift;
    }
  } else {
    int unshifted = offset_pair_width(first, last, 0, 0);
    int unshifted_with_base = offset_pair_width(first, last, first, 0);
    int shifted = offset_pair_width(first, last, 0, key_alignment);
    int shifted_with_base = offset_pair_width(first, last, first, key_alignment);
    int subtracted_and_shifted = offset_pair_width(first, last, first, delta_alignment);

    switch (first_minimum_of_five(unshifted, unshifted_with_base, shifted,
                                 shifted_with_base, subtracted_and_shifted)) {
      case OFFSET_UNSHIFTED:
        offset->base = 0;
        offset->span = cases->sorted_maximum;
        break;
      case OFFSET_UNSHIFTED_WITH_BASE:
        offset->span -= first;
        break;
      case OFFSET_SHIFTED:
        offset->shift = key_alignment;
        offset->base = 0;
        offset->span = cases->sorted_maximum >> key_alignment;
        break;
      case OFFSET_SHIFT_THEN_SUBTRACT:
        offset->shift = key_alignment;
        offset->base >>= key_alignment;
        offset->span = (last - first) >> key_alignment;
        break;
      case OFFSET_SUBTRACT_THEN_SHIFT:
        offset->subtract_before_shift = 1;
        offset->shift = delta_alignment;
        offset->span = (last - first) >> delta_alignment;
        break;
    }
  }

  if (offset->shift) {
    const SdsSwitchCost *shift_cost = offset->shift <= 8 || offset->shift == 16 || offset->shift >= 24
                                    ? &cost->short_shift : &cost->long_shift;
    *space += shift_cost->space;
    *time += shift_cost->time;
  }
  if (offset->base) {
    *space += cost->subtract_base.space;
    *time += cost->subtract_base.time;
  }
  *space += cost->key.space;
  *time += cost->key.time;
  return (int)offset->shift;
}
