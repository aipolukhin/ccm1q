#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_virtual_space_real_size_in_bytes[];
extern char str_empty_2[];
extern char str_v_tokens[];
extern void *token_storage_pool;
extern char str_v_syms[];
extern void *symbol_pool;
extern char str_v_enode[];
extern void *node_pool;
extern char str_v_typev[];
extern void *ccm1q_ref_type_part_pool;
extern char str_v_block[];
extern void *ccm1q_ref_block_part_pool;
extern char str_v_func[];
extern void *saved_token_pool;
extern char str_v_action[];
extern void *ccm1q_ref_action_part_pool;
extern char str_v_preds[];
extern void *ccm1q_ref_predecessor_pool;
extern char str_v_index[];
extern void *ccm1q_ref_pool;
extern char str_v_assigns[];
extern void *ccm1q_ref_assignment_pool;
extern char str_v_bvchunk[];
extern void *bitmap_pool;
extern char str_v_loop[];
extern void *ccm1q_ref_loop_pool;
extern char str_v_members[];
extern void *ccm1q_ref_member_pool;
extern char str_v_objects[];
extern void *ccm_owner_pool;
extern char str_v_objrefs[];
extern void *ccm1q_ref_object_reference_pool;
extern char str_v_tmrg[];
extern void *ccm1q_ref_tail_merge_pool;
extern void __cdecl free_virtual_space(unsigned short *Block);
extern char keep_output_flag;
void print_space_sizes();

void print_space_sizes()
{
  if ( compiler_options.report_pool_sizes )
  {
    lib_printf(str_virtual_space_real_size_in_bytes);
    lib_printf(str_empty_2);
    lib_printf(
      str_v_tokens,
      (*((unsigned short *)token_storage_pool + 6) + 4)
    * *((unsigned short *)token_storage_pool + 5)
    * *((unsigned char *)token_storage_pool + 8)
    + 4 * *((unsigned short *)token_storage_pool + 5)
    + 40);
    lib_printf(
      str_v_syms,
      (*((unsigned short *)symbol_pool + 6) + 4)
    * *((unsigned short *)symbol_pool + 5)
    * *((unsigned char *)symbol_pool + 8)
    + 4 * *((unsigned short *)symbol_pool + 5)
    + 40);
    lib_printf(
      str_v_enode,
      (*((unsigned short *)node_pool + 6) + 4)
    * *((unsigned short *)node_pool + 5)
    * *((unsigned char *)node_pool + 8)
    + 4 * *((unsigned short *)node_pool + 5)
    + 40);
    lib_printf(
      str_v_typev,
      (*((unsigned short *)ccm1q_ref_type_part_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_type_part_pool + 5)
    * *((unsigned char *)ccm1q_ref_type_part_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_type_part_pool + 5)
    + 40);
    lib_printf(
      str_v_block,
      (*((unsigned short *)ccm1q_ref_block_part_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_block_part_pool + 5)
    * *((unsigned char *)ccm1q_ref_block_part_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_block_part_pool + 5)
    + 40);
    lib_printf(
      str_v_func,
      (*((unsigned short *)saved_token_pool + 6) + 4)
    * *((unsigned short *)saved_token_pool + 5)
    * *((unsigned char *)saved_token_pool + 8)
    + 4 * *((unsigned short *)saved_token_pool + 5)
    + 40);
    lib_printf(
      str_v_action,
      (*((unsigned short *)ccm1q_ref_action_part_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_action_part_pool + 5)
    * *((unsigned char *)ccm1q_ref_action_part_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_action_part_pool + 5)
    + 40);
    lib_printf(
      str_v_preds,
      (*((unsigned short *)ccm1q_ref_predecessor_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_predecessor_pool + 5)
    * *((unsigned char *)ccm1q_ref_predecessor_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_predecessor_pool + 5)
    + 40);
    lib_printf(
      str_v_index,
      (*((unsigned short *)ccm1q_ref_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_pool + 5)
    * *((unsigned char *)ccm1q_ref_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_pool + 5)
    + 40);
    lib_printf(
      str_v_assigns,
      (*((unsigned short *)ccm1q_ref_assignment_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_assignment_pool + 5)
    * *((unsigned char *)ccm1q_ref_assignment_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_assignment_pool + 5)
    + 40);
    lib_printf(
      str_v_bvchunk,
      (*((unsigned short *)bitmap_pool + 6) + 4)
    * *((unsigned short *)bitmap_pool + 5)
    * *((unsigned char *)bitmap_pool + 8)
    + 4 * *((unsigned short *)bitmap_pool + 5)
    + 40);
    lib_printf(
      str_v_loop,
      (*((unsigned short *)ccm1q_ref_loop_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_loop_pool + 5)
    * *((unsigned char *)ccm1q_ref_loop_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_loop_pool + 5)
    + 40);
    lib_printf(
      str_v_members,
      (*((unsigned short *)ccm1q_ref_member_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_member_pool + 5)
    * *((unsigned char *)ccm1q_ref_member_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_member_pool + 5)
    + 40);
    lib_printf(
      str_v_objects,
      (*((unsigned short *)ccm_owner_pool + 6) + 4)
    * *((unsigned short *)ccm_owner_pool + 5)
    * *((unsigned char *)ccm_owner_pool + 8)
    + 4 * *((unsigned short *)ccm_owner_pool + 5)
    + 40);
    lib_printf(
      str_v_objrefs,
      (*((unsigned short *)ccm1q_ref_object_reference_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_object_reference_pool + 5)
    * *((unsigned char *)ccm1q_ref_object_reference_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_object_reference_pool + 5)
    + 40);
    lib_printf(
      str_v_tmrg,
      (*((unsigned short *)ccm1q_ref_tail_merge_pool + 6) + 4)
    * *((unsigned short *)ccm1q_ref_tail_merge_pool + 5)
    * *((unsigned char *)ccm1q_ref_tail_merge_pool + 8)
    + 4 * *((unsigned short *)ccm1q_ref_tail_merge_pool + 5)
    + 40);
  }
  if ( !keep_output_flag )
  {
    free_virtual_space((unsigned short *)token_storage_pool);
    free_virtual_space((unsigned short *)symbol_pool);
    free_virtual_space((unsigned short *)node_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_type_part_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_block_part_pool);
    free_virtual_space((unsigned short *)saved_token_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_action_part_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_predecessor_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_assignment_pool);
    free_virtual_space((unsigned short *)bitmap_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_loop_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_member_pool);
    free_virtual_space((unsigned short *)ccm_owner_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_object_reference_pool);
    free_virtual_space((unsigned short *)ccm1q_ref_tail_merge_pool);
  }
}
