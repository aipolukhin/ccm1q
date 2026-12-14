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
void queue_statement_jump(SdsStatementJumpList *jumps, SdsSymbol *label);
void queue_conditional_statement_jump(SdsStatementJumpList *jumps, SdsExpression *condition);
void save_jump_list(SdsStatementJumpList *current, SdsStatementJumpList *saved);
void restore_jump_list(SdsStatementJumpList *current, const SdsStatementJumpList *saved);
void patch_jumps(const SdsStatementJumpList *jumps);
SdsSourceFlowBlock *bb_esw(SdsSourceBranchTable *cases, SdsExpression *selector);
SdsSourceFlowBlock *bb_esw_conditional(SdsSourceBranchTable *cases, SdsExpression *selector,
                                       SdsExpression *split_effects);

SdsSourceFlowBlock *new_block(void);
void init_block_tail(SdsSourceFlowBlock *block);
SdsSourceFlowBlock *begin_flow_block(void);
SdsSourceFlowBlock *begin_successor_block(SdsSourceFlowBlock *predecessor);
SdsSourceFlowBlock *end_block_with_pending_jump(SdsSourceFlowBlock *source);
SdsSourceFlowBlock *end_block_with_condition(SdsExpression *condition);
SdsSourceFlowBlock *end_branch_at_block(SdsSourceFlowBlock *block, SdsExpression *condition,
                                       SdsSourceFlowBlock **block_after);
SdsSourceFlowBlock *append_expression_at_block(SdsSourceFlowBlock *block, SdsExpression *expression);
void end_block_with_return(SdsExpression *value);
void close_with_labelled_jump(SdsSourceFlowBlock *source, SdsSymbol *label_symbol);
void set_jump_target(SdsSourceFlowBlock *source, SdsSourceFlowBlock *target);
void conditional_statement_value(const SdsExpression *conditional);
SdsAction *append_expression(SdsSourceFlowBlock *block, SdsExpression *expression);

SdsAction *bb_aen_blk(SdsSourceFlowBlock *block, SdsExpression *expression,
                      int split_effects);

SdsExpression *item_tree(const SdsSourceStatement *statement);
void adjust_incoming_branch_count(SdsSourceFlowBlock *block, int delta);
int block_ends_in_jump(const SdsSourceFlowBlock *block);
int block_is_empty(const SdsSourceFlowBlock *block);
int is_empty_jump_block(const SdsSourceFlowBlock *block);
int is_empty_void_return_block(const SdsSourceFlowBlock *block);
int is_empty_fall_block(const SdsSourceFlowBlock *block);
int falls_into(const SdsSourceFlowBlock *block, const SdsSourceFlowBlock *next);
void clear_folded_exit_action(SdsSourceFlowBlock *block);
void move_deferred_branch_labels(SdsSourceFlowBlock *destination, SdsSourceFlowBlock *source);
void drop_label_actions(SdsSourceFlowBlock *block);
int no_code_after(const SdsAction *action);
int is_code_action(const SdsAction *action);
void remove_code(SdsSourceFlowBlock *block, SdsAction *first);

void find_block_predecessors(SdsSourceFlowBlock *first);
void number_blocks(SdsSourceFlowBlock *first);
void mark_reachable(SdsSourceFlowBlock *first);
void rebuild_block_items(SdsSourceFlowBlock *block);
void rebuild_items(SdsSourceFlowBlock *first);
SdsSourceFlowBlock *allocate_flow_block(void);
void build_depth_first_order(SdsSourceFlowBlock *first);
void flow_order_dfs(SdsSourceFlowBlock *block);
void append_flow_order_block(SdsSourceFlowBlock *block);
void lv_repair_block(SdsSourceFlowBlock *block);
#ifndef CCM1Q_DATA_SECTION
extern SdsSourceFlowBlock *ccm1q_flow_head;
extern SdsSourceFlowBlock *ccm1q_flow_tail;
extern unsigned int ccm1q_flow_ordinal;
#endif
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

void init_generation(SdsBasicBlock *resume_block);

void remove_predecessor(SdsSourceFlowBlock *block, SdsSourceFlowBlock *predecessor);
void replace_predecessor(SdsSourceFlowBlock *block, SdsSourceFlowBlock *old_predecessor,
                         SdsSourceFlowBlock *new_predecessor);
void replace_in_successor_preds(SdsSourceFlowBlock *old_predecessor, SdsSourceFlowBlock *new_predecessor);
int refresh_block_code_flag(SdsSourceFlowBlock *block);
void redirect_tail(SdsSourceFlowBlock *block, SdsAction *merge_action, SdsSourceFlowBlock *target);

#endif
