/* 00429456 open_pools (READ: the fifteen virtual spaces opened (vopen of their descriptors and init callbacks), then init_generation, reset_state, the predecessor chunk free list reset) */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern void *symbol_pool __asm__("DAT_004a2b24");
extern char *__cdecl vopen(const SdsVirtualPoolOptions *options, SdsVirtualPoolLimitHandler on_limit) __asm__("FUN_0048e590");
extern SdsVirtualPoolOptions *virtual_pool_options __asm__("PTR_DAT_004b59c0");
extern void __cdecl fatal_symbol_pool_limit(void) __asm__("FUN_00429614");
extern void *node_pool __asm__("DAT_004a2b28");
extern void __cdecl fatal_expression_node_pool_limit(void) __asm__("FUN_0042962c");
extern void *ccm1q_ref_004a2b2c __asm__("DAT_004a2b2c");
extern void __cdecl fatal_type_part_pool_limit(void) __asm__("FUN_00429644");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
extern void __cdecl fatal_block_part_pool_limit(void) __asm__("FUN_0042965c");
extern void *saved_token_pool __asm__("DAT_004a2b34");
extern void __cdecl fatal_function_pragma_pool_limit(void) __asm__("FUN_00429674");
extern void *ccm1q_ref_004a2b38 __asm__("DAT_004a2b38");
extern void __cdecl fatal_action_part_pool_limit(void) __asm__("FUN_0042968c");
extern void *ccm1q_ref_004a2b3c __asm__("DAT_004a2b3c");
extern void __cdecl fatal_predecessor_pool_limit(void) __asm__("FUN_004296a4");
extern void *ccm1q_ref_004a2b40 __asm__("DAT_004a2b40");
extern void __cdecl fatal_index_pool_limit(void) __asm__("FUN_00429734");
extern void *ccm1q_ref_004a2b5c __asm__("DAT_004a2b5c");
extern void __cdecl fatal_assignment_pool_limit(void) __asm__("FUN_0042974c");
extern void *ccm1q_ref_004a2b4c __asm__("DAT_004a2b4c");
extern void __cdecl fatal_bit_vector_chunk_pool_limit(void) __asm__("FUN_004296bc");
extern void *ccm1q_ref_004a2b44 __asm__("DAT_004a2b44");
extern void __cdecl fatal_loop_pool_limit(void) __asm__("FUN_004296d4");
extern void *ccm1q_ref_004a2b48 __asm__("DAT_004a2b48");
extern void __cdecl fatal_member_pool_limit(void) __asm__("FUN_004296ec");
extern void *ccm_owner_pool __asm__("DAT_004a2b50");
extern void __cdecl fatal_object_pool_limit(void) __asm__("FUN_00429704");
extern void *ccm1q_ref_004a2b54 __asm__("DAT_004a2b54");
extern void __cdecl fatal_object_reference_pool_limit(void) __asm__("FUN_0042971c");
extern void *ccm1q_ref_004a2b58 __asm__("DAT_004a2b58");
extern void __cdecl fatal_tail_merge_pool_limit(void) __asm__("FUN_00429764");
extern int __cdecl init_generation(struct SdsCompilerBlockCandidate *a1) __asm__("FUN_0040acd1");
extern int reset_state(void) __asm__("FUN_004617f0");
extern int reset_pred_chunk_free_list(void) __asm__("FUN_0046a200");
extern int ccm1q_index_chunks __asm__("DAT_004bd668");
int open_pools() __asm__("FUN_00429456");

int open_pools()
{
  int result; // eax

  symbol_pool = (void *)vopen(&virtual_pool_options[1], fatal_symbol_pool_limit);
  node_pool = (void *)vopen(&virtual_pool_options[2], fatal_expression_node_pool_limit);
  ccm1q_ref_004a2b2c = (void *)vopen(&virtual_pool_options[3], fatal_type_part_pool_limit);
  ccm1q_ref_004a2b30 = (void *)vopen(&virtual_pool_options[4], fatal_block_part_pool_limit);
  saved_token_pool = (void *)vopen(&virtual_pool_options[5], fatal_function_pragma_pool_limit);
  ccm1q_ref_004a2b38 = (void *)vopen(&virtual_pool_options[6], fatal_action_part_pool_limit);
  ccm1q_ref_004a2b3c = (void *)vopen(&virtual_pool_options[7], fatal_predecessor_pool_limit);
  ccm1q_ref_004a2b40 = (void *)vopen(&virtual_pool_options[8], fatal_index_pool_limit);
  ccm1q_ref_004a2b5c = (void *)vopen(&virtual_pool_options[9], fatal_assignment_pool_limit);
  ccm1q_ref_004a2b4c = (void *)vopen(&virtual_pool_options[10], fatal_bit_vector_chunk_pool_limit);
  ccm1q_ref_004a2b44 = (void *)vopen(&virtual_pool_options[11], fatal_loop_pool_limit);
  ccm1q_ref_004a2b48 = (void *)vopen(&virtual_pool_options[12], fatal_member_pool_limit);
  ccm_owner_pool = (void *)vopen(&virtual_pool_options[13], fatal_object_pool_limit);
  ccm1q_ref_004a2b54 = (void *)vopen(&virtual_pool_options[14], fatal_object_reference_pool_limit);
  ccm1q_ref_004a2b58 = (void *)vopen(&virtual_pool_options[15], fatal_tail_merge_pool_limit);
  init_generation(nullptr);
  reset_state();
  result = reset_pred_chunk_free_list();
  ccm1q_index_chunks = 0;
  return result;
}
