#ifndef CCM1Q_FLOW_BLOCKS_H
#define CCM1Q_FLOW_BLOCKS_H

#include "../compiler_records.h"

typedef struct SdsDeferredJump {
  struct SdsDeferredJump *next;
  SdsSourceFlowBlock *source;
} SdsDeferredJump;

typedef struct SdsStatementJumpList {
  SdsDeferredJump *pending;
  SdsSourceFlowBlock *target;
} SdsStatementJumpList;

_Static_assert(sizeof(SdsDeferredJump) == sizeof(SdsDeferredBranchLabel),
               "deferred branches share the block part pool cell size");
_Static_assert(sizeof(SdsStatementJumpList) == 8 &&
               __builtin_offsetof(SdsStatementJumpList, target) == 4,
               "statement jump list layout");

extern SdsSourceFlowBlock *current_block;
extern SdsStatementJumpList break_jumps;
extern SdsStatementJumpList continue_jumps;

void *allocate_block_part_cell(void);
void queue_statement_jump(SdsStatementJumpList *jumps, int label);
void queue_conditional_statement_jump(SdsStatementJumpList *jumps, SdsExpression *condition);
void save_jump_list(SdsStatementJumpList *current, SdsStatementJumpList *saved);
void restore_jump_list(SdsStatementJumpList *current, const SdsStatementJumpList *saved);
void patch_jumps(const SdsStatementJumpList *jumps);
SdsSourceFlowBlock *bb_esw(SdsSourceBranchTable *cases, SdsExpression *selector);
SdsSourceFlowBlock *bb_esw_conditional(SdsSourceBranchTable *cases, SdsExpression *selector,
                                       SdsExpression *split_effects);

SdsAction *bb_aen_blk(SdsSourceFlowBlock *block, SdsExpression *expression,
                      int split_effects);

SdsExpression *item_tree(const SdsSourceStatement *statement);
void find_block_predecessors(SdsSourceFlowBlock *first);
void add_predecessor(SdsSourceFlowBlock *successor, SdsSourceFlowBlock *predecessor);
SdsSourceNeighborChunk *new_pred_chunk(void);
void free_pred_chunk(SdsSourceNeighborChunk *chunk);
int opt_tail(SdsSourceFlowBlock *first);
int find_loop_invariants(SdsSourceFlowBlock *first);
int dump_blocks(const SdsSourceFlowBlock *first);
int dump_blocks_to_stream(FILE *stream, const SdsSourceFlowBlock *first);
int dump_block_action(FILE *stream, const SdsAction *action, const SdsSourceFlowBlock *block);
int dump_block_predecessors(const SdsSourceFlowBlock *first);
#ifndef CCM1Q_DATA_SECTION
extern SdsSourceNeighborChunk *pred_chunk_free_list;
extern SdsSourceFlowBlock *invariant_analysis_first_block;
#endif

#endif
