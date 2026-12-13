#include "compiler_abi.h"
#include "statement_allocation.h"
#include "memory_options.h"

extern SdsVirtualPool *symbol_pool;
extern SdsVirtualPoolOptions *virtual_pool_options;
void fatal_symbol_pool_limit(void);
extern SdsVirtualPool *node_pool;
void fatal_expression_node_pool_limit(void);
extern SdsVirtualPool *type_part_pool;
void fatal_type_part_pool_limit(void);
extern SdsVirtualPool *block_part_pool;
void fatal_block_part_pool_limit(void);
extern SdsVirtualPool *saved_token_pool;
void fatal_function_pragma_pool_limit(void);
extern SdsVirtualPool *action_part_pool;
void fatal_action_part_pool_limit(void);
extern SdsVirtualPool *predecessor_pool;
void fatal_predecessor_pool_limit(void);
extern SdsVirtualPool *index_pool;
void fatal_index_pool_limit(void);
extern SdsVirtualPool *assignment_pool;
void fatal_assignment_pool_limit(void);
extern SdsVirtualPool *bitmap_pool;
void fatal_bit_vector_chunk_pool_limit(void);
extern SdsVirtualPool *loop_pool;
void fatal_loop_pool_limit(void);
extern SdsVirtualPool *member_pool;
void fatal_member_pool_limit(void);
extern SdsVirtualPool *ccm_owner_pool;
void fatal_object_pool_limit(void);
extern SdsVirtualPool *object_reference_pool;
void fatal_object_reference_pool_limit(void);
extern SdsVirtualPool *tail_merge_pool;
void fatal_tail_merge_pool_limit(void);
int init_generation(struct SdsBasicBlock *);
void __stdcall reset_state(void);
void reset_pred_chunk_free_list(void);

void open_pools(void)
{
  static const struct {
    SdsVirtualPool **destination;
    enum SdsVirtualPoolKind kind;
    SdsVirtualPoolLimitHandler on_limit;
  } openings[] = {
    {&symbol_pool, SDS_POOL_SYMBOL, fatal_symbol_pool_limit},
    {&node_pool, SDS_POOL_EXPRESSION, fatal_expression_node_pool_limit},
    {&type_part_pool, SDS_POOL_TYPE_PART, fatal_type_part_pool_limit},
    {&block_part_pool, SDS_POOL_BLOCK_PART, fatal_block_part_pool_limit},
    {&saved_token_pool, SDS_POOL_SAVED_TOKEN, fatal_function_pragma_pool_limit},
    {&action_part_pool, SDS_POOL_ACTION_PART, fatal_action_part_pool_limit},
    {&predecessor_pool, SDS_POOL_PREDECESSOR, fatal_predecessor_pool_limit},
    {&index_pool, SDS_POOL_INDEX, fatal_index_pool_limit},
    {&assignment_pool, SDS_POOL_ASSIGNMENT, fatal_assignment_pool_limit},
    {&bitmap_pool, SDS_POOL_BITMAP, fatal_bit_vector_chunk_pool_limit},
    {&loop_pool, SDS_POOL_LOOP, fatal_loop_pool_limit},
    {&member_pool, SDS_POOL_MEMBER, fatal_member_pool_limit},
    {&ccm_owner_pool, SDS_POOL_OWNER, fatal_object_pool_limit},
    {&object_reference_pool, SDS_POOL_OBJECT_REFERENCE, fatal_object_reference_pool_limit},
    {&tail_merge_pool, SDS_POOL_TAIL_MERGE, fatal_tail_merge_pool_limit},
  };

  for (unsigned int index = 0; index < sizeof(openings) / sizeof(*openings); ++index) {
    *openings[index].destination =
      vopen(&virtual_pool_options[openings[index].kind], openings[index].on_limit);
  }
  init_generation(0);
  reset_state();
  reset_pred_chunk_free_list();
  statement_allocation_chunks = NULL;
}
