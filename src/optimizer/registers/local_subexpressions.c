#include "compiler_abi.h"
#include "memory_options.h"
#include "options_file.h"
#include "subexpression_analysis.h"

extern SdsSubexpression *subexpression_head;
extern SdsSubexpression *subexpression_tail;
SdsSubexpression **allocate_subexpression(SdsSubexpression **slot);
int promote_costly_objects(void);
int replace_common_subexpression(void);
int scan_block_subexpressions(const SdsSourceFlowBlock *block);
int vfree(char *, unsigned int);
extern SdsVirtualPool *tail_merge_pool;
unsigned int dump_blocks(const SdsBasicBlock *block);
int local_subexpressions(SdsBasicBlock *first_block)
{
  int result;
  int block_replacements;
  SdsSubexpression *pool_marker;
  int total_replacements;
  SdsBasicBlock *block;

  result = compiler_options.eliminate_local_common_subexpressions;
  if ( compiler_options.eliminate_local_common_subexpressions )
  {
    total_replacements = 0;
    for ( block = first_block; block; block = block->next )
    {
      subexpression_head = 0;
      subexpression_tail = 0;
      allocate_subexpression(&pool_marker);
      scan_block_subexpressions((const SdsSourceFlowBlock *)block);
      promote_costly_objects();
      block_replacements = replace_common_subexpression();
      total_replacements += block_replacements;
      vfree((char *)tail_merge_pool, (unsigned int)pool_marker);
    }
    result = compiler_options.dump_function_passes;
    if ( compiler_options.dump_function_passes )
    {
      if ( total_replacements )
        return dump_blocks(first_block);
    }
  }
  return result;
}
