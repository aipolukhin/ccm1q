#ifndef CCM1Q_SWITCH_COST_H
#define CCM1Q_SWITCH_COST_H

typedef struct SdsSwitchCost {
  unsigned int space;
  unsigned int time;
} SdsSwitchCost;

/* One row for each of the byte, word and long selector sizes. */
typedef struct SdsSwitchCostRow {
  unsigned char narrow_size_threshold;
  unsigned char narrow_time_threshold;
  unsigned short threshold_padding;
  SdsSwitchCost short_shift;
  SdsSwitchCost long_shift;
  SdsSwitchCost key;
  SdsSwitchCost subtract_base;
  unsigned int linear_setup_space;
  unsigned int linear_reserved;
  SdsSwitchCost direct_setup;
  unsigned int direct_entry_space;
  unsigned int direct_reserved;
  unsigned int run_setup_space;
  unsigned int run_reserved;
  unsigned int binary_setup_space;
  unsigned int binary_reserved[2];
  unsigned int binary_empty_time;
  SdsSwitchCost offset_setup;
  unsigned int offset_reserved;
  unsigned int offset_pair_time;
  unsigned int offset_entry_space;
  unsigned int padding;
} SdsSwitchCostRow;

typedef struct SdsSwitchOffset {
  unsigned int subtract_before_shift;
  unsigned int shift;
  unsigned int base;
  unsigned int span;
} SdsSwitchOffset;

typedef struct SdsSwitchNarrowing {
  int shift;
  int limit;
  int entry_bytes;
} SdsSwitchNarrowing;

_Static_assert(sizeof(SdsSwitchCostRow) == 108
               && __builtin_offsetof(SdsSwitchCostRow, direct_setup) == 44
               && __builtin_offsetof(SdsSwitchCostRow, offset_setup) == 84,
               "switch cost row layout");
_Static_assert(sizeof(SdsSwitchOffset) == 16 && sizeof(SdsSwitchNarrowing) == 12,
               "switch strategy argument layout");

int choose_offset_shift(SdsSourceFlowBlock *block, unsigned int *time,
                        unsigned int *space, const SdsSwitchCostRow **cost_row,
                        int use_signed_range, int fixed_shift, SdsSwitchOffset *offset);
int choose_narrow_shift(SdsSourceFlowBlock *block, unsigned int *time,
                        unsigned int *space, const SdsSwitchCostRow **cost_row,
                        int sorted, SdsSwitchNarrowing *narrowing);

#endif
