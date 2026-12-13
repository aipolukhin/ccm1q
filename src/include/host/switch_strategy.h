#ifndef CCM1Q_SWITCH_STRATEGY_H
#define CCM1Q_SWITCH_STRATEGY_H

#include "../compiler_records.h"

enum {
  SDS_SWITCH_CASE_CHUNK_BYTES = sizeof(SdsSwitchCaseChunk)
      + SDS_SWITCH_CASES_PER_CHUNK * sizeof(SdsSwitchCase)
};

SdsSwitchCaseChunk **allocate_block128(SdsSwitchCaseChunk **allocation_out);
void copy_block_list(const SdsSwitchCaseChunk *source, SdsSwitchCaseChunk **head,
                     SdsSwitchCaseChunk **tail, int copy_entries);
int compare_case_values(const void *first, const void *second);
int build_case_table(const SdsSourceFlowBlock *switch_block, SdsSourceBranchTable *cases);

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
int emit_binary_tree(const SdsSourceBranchTable *table, const SdsExpression *selector,
    SdsSwitchCaseIterator low, SdsSwitchCaseIterator high, int default_label,
    unsigned int low_bound, unsigned int high_bound, int shift);

int switch_binary(SdsSourceBranchTable *table, SdsSourceFlowBlock *block, unsigned int *range);
int switch_linears(SdsSourceBranchTable *table, SdsSourceFlowBlock *block, unsigned int *range);
void switch_direct(SdsSourceBranchTable *table, SdsSourceFlowBlock *block, unsigned int *range);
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
 * uses the strategy's argument values and discards the callback results. */
typedef union SdsSwitchCostRoutine {
  unsigned int (*linearu)(int, int, unsigned int *, unsigned int *, int *);
  int (*direct)(unsigned int *, int, unsigned int *, unsigned int *, int);
  unsigned int (*linears)(unsigned int, int, unsigned int *, unsigned int *, int *);
  unsigned int *(*binary)(unsigned int, int, unsigned int *, unsigned int *, int *);
  unsigned int (*search_direct)(unsigned int *, int, unsigned int *, unsigned int *, int);
} SdsSwitchCostRoutine;

typedef union SdsSwitchEmitRoutine {
  void (*linearu)(int, unsigned int *, unsigned int *);
  void (*direct)(SdsSourceBranchTable *, SdsSourceFlowBlock *, unsigned int *);
  int (*with_result)(SdsSourceBranchTable *, SdsSourceFlowBlock *, unsigned int *);
  int (*search_direct)(unsigned int *, unsigned int *, unsigned int *);
} SdsSwitchEmitRoutine;

typedef struct SdsSwitchStrategy {
  const char *name;
  SdsSwitchCostRoutine cost;
  SdsSwitchEmitRoutine emit;
  unsigned int flags;
  unsigned int space;
  unsigned int time;
  unsigned int score;
  int arguments[5];
} SdsSwitchStrategy;

_Static_assert(sizeof(SdsSwitchStrategy) == 0x30, "SDS switch strategy stride");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, space) == 0x10, "SDS switch space cost");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, time) == 0x14, "SDS switch time cost");
_Static_assert(__builtin_offsetof(SdsSwitchStrategy, arguments) == 0x1c, "SDS switch callback arguments");

#endif
