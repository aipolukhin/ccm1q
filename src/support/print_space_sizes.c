#include "compiler_abi.h"
#include "memory_options.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_virtual_space_real_size_in_bytes[];
extern char str_empty_2[];
extern char str_v_tokens[];
extern SdsVirtualPool *token_storage_pool;
extern char str_v_syms[];
extern SdsVirtualPool *symbol_pool;
extern char str_v_enode[];
extern SdsVirtualPool *node_pool;
extern char str_v_typev[];
extern SdsVirtualPool *type_part_pool;
extern char str_v_block[];
extern SdsVirtualPool *block_part_pool;
extern char str_v_func[];
extern SdsVirtualPool *saved_token_pool;
extern char str_v_action[];
extern SdsVirtualPool *action_part_pool;
extern char str_v_preds[];
extern SdsVirtualPool *predecessor_pool;
extern char str_v_index[];
extern SdsVirtualPool *index_pool;
extern char str_v_assigns[];
extern SdsVirtualPool *assignment_pool;
extern char str_v_bvchunk[];
extern SdsVirtualPool *bitmap_pool;
extern char str_v_loop[];
extern SdsVirtualPool *loop_pool;
extern char str_v_members[];
extern SdsVirtualPool *member_pool;
extern char str_v_objects[];
extern SdsVirtualPool *ccm_owner_pool;
extern char str_v_objrefs[];
extern SdsVirtualPool *object_reference_pool;
extern char str_v_tmrg[];
extern SdsVirtualPool *tail_merge_pool;

extern char keep_output_flag;

static unsigned int pool_capacity_bytes(const SdsVirtualPool *pool)
{
  return (pool->buffer_bytes + sizeof(char *)) * pool->group_capacity * pool->buffers_per_group
       + sizeof(char **) * pool->group_capacity + sizeof(*pool);
}

void print_space_sizes(void)
{
  static const struct {
    const char *format;
    SdsVirtualPool *const *pool;
  } reports[] = {
    {str_v_tokens, &token_storage_pool},
    {str_v_syms, &symbol_pool},
    {str_v_enode, &node_pool},
    {str_v_typev, &type_part_pool},
    {str_v_block, &block_part_pool},
    {str_v_func, &saved_token_pool},
    {str_v_action, &action_part_pool},
    {str_v_preds, &predecessor_pool},
    {str_v_index, &index_pool},
    {str_v_assigns, &assignment_pool},
    {str_v_bvchunk, &bitmap_pool},
    {str_v_loop, &loop_pool},
    {str_v_members, &member_pool},
    {str_v_objects, &ccm_owner_pool},
    {str_v_objrefs, &object_reference_pool},
    {str_v_tmrg, &tail_merge_pool},
  };

  if (compiler_options.report_pool_sizes) {
    lib_printf(str_virtual_space_real_size_in_bytes);
    lib_printf(str_empty_2);
    for (unsigned int index = 0; index < sizeof(reports) / sizeof(*reports); ++index)
      lib_printf(reports[index].format, (long)pool_capacity_bytes(*reports[index].pool));
  }

  if (!keep_output_flag) {
    for (unsigned int index = 0; index < sizeof(reports) / sizeof(*reports); ++index)
      free_virtual_space(*reports[index].pool);
  }
}
