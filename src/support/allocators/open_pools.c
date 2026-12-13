#include "compiler_abi.h"
#include "statement_allocation.h"
#include "memory_options.h"

extern void *symbol_pool;
char *vopen(const SdsVirtualPoolOptions *options, SdsVirtualPoolLimitHandler on_limit);
extern SdsVirtualPoolOptions *virtual_pool_options;
void fatal_symbol_pool_limit(void);
extern void *node_pool;
void fatal_expression_node_pool_limit(void);
extern void *ccm1q_ref_type_part_pool;
void fatal_type_part_pool_limit(void);
extern void *ccm1q_ref_block_part_pool;
void fatal_block_part_pool_limit(void);
extern void *saved_token_pool;
void fatal_function_pragma_pool_limit(void);
extern void *ccm1q_ref_action_part_pool;
void fatal_action_part_pool_limit(void);
extern void *ccm1q_ref_predecessor_pool;
void fatal_predecessor_pool_limit(void);
extern void *ccm1q_ref_pool;
void fatal_index_pool_limit(void);
extern void *ccm1q_ref_assignment_pool;
void fatal_assignment_pool_limit(void);
extern void *bitmap_pool;
void fatal_bit_vector_chunk_pool_limit(void);
extern void *ccm1q_ref_loop_pool;
void fatal_loop_pool_limit(void);
extern void *ccm1q_ref_member_pool;
void fatal_member_pool_limit(void);
extern void *ccm_owner_pool;
void fatal_object_pool_limit(void);
extern void *ccm1q_ref_object_reference_pool;
void fatal_object_reference_pool_limit(void);
extern void *ccm1q_ref_tail_merge_pool;
void fatal_tail_merge_pool_limit(void);
int init_generation(struct SdsBasicBlock *);
void __stdcall reset_state(void);
int reset_pred_chunk_free_list(void);
int open_pools(void)
{
  int result;

  symbol_pool = (void *)vopen(&virtual_pool_options[1], fatal_symbol_pool_limit);
  node_pool = (void *)vopen(&virtual_pool_options[2], fatal_expression_node_pool_limit);
  ccm1q_ref_type_part_pool = (void *)vopen(&virtual_pool_options[3], fatal_type_part_pool_limit);
  ccm1q_ref_block_part_pool = (void *)vopen(&virtual_pool_options[4], fatal_block_part_pool_limit);
  saved_token_pool = (void *)vopen(&virtual_pool_options[5], fatal_function_pragma_pool_limit);
  ccm1q_ref_action_part_pool = (void *)vopen(&virtual_pool_options[6], fatal_action_part_pool_limit);
  ccm1q_ref_predecessor_pool = (void *)vopen(&virtual_pool_options[7], fatal_predecessor_pool_limit);
  ccm1q_ref_pool = (void *)vopen(&virtual_pool_options[8], fatal_index_pool_limit);
  ccm1q_ref_assignment_pool = (void *)vopen(&virtual_pool_options[9], fatal_assignment_pool_limit);
  bitmap_pool = (void *)vopen(&virtual_pool_options[10], fatal_bit_vector_chunk_pool_limit);
  ccm1q_ref_loop_pool = (void *)vopen(&virtual_pool_options[11], fatal_loop_pool_limit);
  ccm1q_ref_member_pool = (void *)vopen(&virtual_pool_options[12], fatal_member_pool_limit);
  ccm_owner_pool = (void *)vopen(&virtual_pool_options[13], fatal_object_pool_limit);
  ccm1q_ref_object_reference_pool = (void *)vopen(&virtual_pool_options[14], fatal_object_reference_pool_limit);
  ccm1q_ref_tail_merge_pool = (void *)vopen(&virtual_pool_options[15], fatal_tail_merge_pool_limit);
  init_generation(0);
  reset_state();
  result = reset_pred_chunk_free_list();
  statement_allocation_chunks = NULL;
  return result;
}
