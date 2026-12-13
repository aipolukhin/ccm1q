#include "compiler_abi.h"
#include "options_file.h"
#include "subexpression_analysis.h"

extern SdsSubexpression *subexpression_head;
extern SdsSubexpression *subexpression_tail;
extern SdsSubexpression **__cdecl allocate_subexpression(SdsSubexpression **slot);
extern int __cdecl promote_costly_objects(void);
extern int __cdecl replace_common_subexpression(void);
extern int __cdecl scan_block_subexpressions(const SdsSourceFlowBlock *block);
extern int __cdecl vfree(char *, unsigned int);
extern void *ccm1q_ref_tail_merge_pool;
extern unsigned int __cdecl dump_blocks(const SdsBasicBlock *block);
int __cdecl local_subexpressions(SdsBasicBlock *first_block);

int __cdecl local_subexpressions(SdsBasicBlock *first_block)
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
      vfree((char *)ccm1q_ref_tail_merge_pool, (unsigned int)pool_marker);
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
