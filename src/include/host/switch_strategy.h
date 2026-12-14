#ifndef CCM1Q_SWITCH_STRATEGY_H
#define CCM1Q_SWITCH_STRATEGY_H

#include "../compiler_records.h"
#include "switch_cost.h"

enum {
  SDS_SWITCH_CASE_CHUNK_BYTES = sizeof(SdsSwitchCaseChunk)
      + SDS_SWITCH_CASES_PER_CHUNK * sizeof(SdsSwitchCase)
};

SdsSwitchCaseChunk **allocate_block128(SdsSwitchCaseChunk **allocation_out);
void copy_block_list(const SdsSwitchCaseChunk *source, SdsSwitchCaseChunk **head,
                     SdsSwitchCaseChunk **tail, int copy_entries);
typedef struct SdsSwitchParseState {
  SdsTypeHeader case_type;
  unsigned char case_unsigned;
  SdsSourceFlowBlock *block;
  SdsSourceBranchTable *table;
  SdsExpression *value;
} SdsSwitchParseState;

_Static_assert(sizeof(SdsSwitchParseState) == 24 &&
               __builtin_offsetof(SdsSwitchParseState, block) == 12 &&
               __builtin_offsetof(SdsSwitchParseState, value) == 20,
               "switch parse state layout");

extern SdsSwitchParseState active_switch;

int compare_case_values(const void *first, const void *second);
int apply_switch_pragma(const char *scope, const char *setting);
void build_case_table(const SdsSourceFlowBlock *switch_block, SdsSourceBranchTable *cases);

typedef struct SdsSwitchCaseIterator {
  unsigned int case_index;
  SdsSwitchCaseChunk *chunk;
  unsigned int index_in_chunk;
  const SdsSourceBranchTable *table;
} SdsSwitchCaseIterator;

_Static_assert(sizeof(SdsSwitchCaseIterator) == 16, "switch case iterator size");

SdsSwitchCaseIterator *make_chunk_iterator(SdsSwitchCaseIterator *result,
    const SdsSourceBranchTable *table, unsigned int case_index);
SdsSwitchCaseIterator *next_chunk_iterator(SdsSwitchCaseIterator *result,
    const SdsSwitchCaseIterator *iterator);
SdsSwitchCaseIterator *previous_chunk_iterator(SdsSwitchCaseIterator *result,
    const SdsSwitchCaseIterator *iterator);
int switch_case_value(const SdsSwitchCaseIterator *iterator);
SdsSourceFlowBlock *switch_case_target(const SdsSwitchCaseIterator *iterator);
void emit_binary_tree(const SdsSourceBranchTable *table, const SdsExpression *selector,
    SdsSwitchCaseIterator low, SdsSwitchCaseIterator high, int default_label,
    unsigned int low_bound, unsigned int high_bound, int shift);

void emit_selector_rotation(SdsExpression *selector, int count);
int switch_range(SdsSourceFlowBlock *block, const SdsSwitchNarrowing *range);
int switch_prepare(SdsSourceFlowBlock *block, unsigned int *base_out, int *bias_out,
                   const SdsSwitchOffset *range);
int gen_tabentry(const SdsSourceBranchTable *cases, unsigned int entry_index,
                 const char *directive, const char *table_name);
char *t_gsdirect(const SdsExpression *selector, unsigned int offsets_label, unsigned int values_label,
                int case_count, int entry_width, const char **value_directive, unsigned int default_label);
void emit_switch(SdsSourceBranchTable *cases, SdsSourceFlowBlock *block);
void switch_linear(SdsSourceBranchTable *table, SdsSourceFlowBlock *block, const SdsSwitchNarrowing *range);
void switch_binary(SdsSourceBranchTable *table, SdsSourceFlowBlock *block, const SdsSwitchNarrowing *range);
void switch_linears(SdsSourceBranchTable *table, SdsSourceFlowBlock *block, const SdsSwitchNarrowing *range);
void switch_direct(SdsSourceBranchTable *table, SdsSourceFlowBlock *block, const SdsSwitchOffset *range);
void switch_sdirect(SdsSourceBranchTable *table, SdsSourceFlowBlock *block, const SdsSwitchOffset *range);
int emit_case_entry(const char *directive, const char *base, const SdsSourceFlowBlock *target, int value);

enum SdsSwitchStrategyKind {
  SWITCH_LINEARU,
  SWITCH_DIRECT,
  SWITCH_LINEARS,
  SWITCH_BINARY,
  SWITCH_SEARCH_DIRECT,
  SWITCH_STRATEGY_COUNT,
};

enum {
  SWITCH_SUPPORTS_FREQUENCY_ORDER = 1,
  SWITCH_USES_DIRECT_TABLE = 2,
};

/* Each strategy supplies a cost estimate and an emitter. The dispatcher
 * uses the argument record appropriate to each strategy. */
void jump_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchNarrowing *plan);
void run_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchNarrowing *plan);
void packed_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchNarrowing *plan);
void range_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchOffset *plan);
void offset_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchOffset *plan);

typedef union SdsSwitchCostRoutine {
  void (*narrowed)(const SdsSourceBranchTable *, SdsSourceFlowBlock *,
                   unsigned int *, unsigned int *, SdsSwitchNarrowing *);
  void (*indexed)(const SdsSourceBranchTable *, SdsSourceFlowBlock *,
                  unsigned int *, unsigned int *, SdsSwitchOffset *);
} SdsSwitchCostRoutine;

typedef union SdsSwitchPlan {
  SdsSwitchNarrowing narrowed;
  SdsSwitchOffset indexed;
  struct {
    unsigned int diagnostic_arguments[2];
    unsigned int format_words[2];
    unsigned int reserved_word;
  } encoded;
} SdsSwitchPlan;

_Static_assert(sizeof(SdsSwitchPlan) == 20, "switch plan layout");

typedef union SdsSwitchEmitRoutine {
  void (*narrowed)(SdsSourceBranchTable *, SdsSourceFlowBlock *, const SdsSwitchNarrowing *);
  void (*indexed)(SdsSourceBranchTable *, SdsSourceFlowBlock *, const SdsSwitchOffset *);
} SdsSwitchEmitRoutine;

typedef struct SdsSwitchStrategy {
  const char *name;
  SdsSwitchCostRoutine cost;
  SdsSwitchEmitRoutine emit;
  unsigned int flags;
  unsigned int space;
  unsigned int time;
  unsigned int score;
  SdsSwitchPlan plan;
} SdsSwitchStrategy;

_Static_assert(sizeof(SdsSwitchStrategy) == 0x30, "SDS switch strategy stride");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, space) == 0x10, "SDS switch space cost");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, time) == 0x14, "SDS switch time cost");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, plan) == 0x1c, "SDS switch callback arguments");

#endif
