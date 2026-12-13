#ifndef CCM1Q_TAIL_MERGING_H
#define CCM1Q_TAIL_MERGING_H

#include "../compiler_records.h"

typedef struct SdsTailEnd {
    SdsSourceFlowBlock *block;
    SdsAction *split_action;
    unsigned int block_number;
} SdsTailEnd;

typedef struct SdsTailMatch {
    struct SdsTailMatch *next;
    unsigned int action_count;
    SdsTailEnd first;
    SdsTailEnd second;
} SdsTailMatch;

typedef struct SdsTailMergeGroup {
    struct SdsTailMergeGroup *next;
    SdsSourceFlowBlock *target;
    SdsTailMatch *matches;
} SdsTailMergeGroup;

_Static_assert(__builtin_offsetof(SdsTailMatch, first) == 8
               && __builtin_offsetof(SdsTailMatch, second) == 20
               && sizeof(SdsTailMatch) == 32
               && sizeof(SdsTailMergeGroup) == 12, "tail merge pool records");

void find_extent(SdsTailMatch *extent, SdsSourceFlowBlock *first, SdsSourceFlowBlock *second);
SdsAction *an_exp(SdsAction *start);
SdsAction *an_merge(SdsAction *start);
SdsTailMergeGroup *allocate_tail_merge_group(void);
SdsTailMatch *allocate_tail_match(void);
SdsTailMergeGroup *tail_match_group(SdsSourceFlowBlock *target);
void record_tail_match(const SdsTailMatch *extent);
void insert_tail_match(SdsTailMergeGroup *group, SdsTailMatch *match);

#endif
