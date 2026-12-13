#include "compiler_abi.h"
#include "compiler_operators.h"

extern SdsReuseEntry *reuse_entries;
extern int compare_saw_volatile;
int claim_reused_register(int, short, int);
int ccm_same_expression(int, int);
void reuse_register_value(int node)
{
  const SdsExpression *expression = (const SdsExpression *)node;

  if ( reuse_entries && (backend_opcode_class_flags[(signed char)expression->opcode] & EXPR_CLASS_LEAF) == 0 )
  {
    for ( SdsReuseEntry *entry = reuse_entries; entry; entry = entry->next )
    {
      compare_saw_volatile = 0;
      if ( ccm_same_expression(node, (int)entry->expression) && !compare_saw_volatile )
      {
        claim_reused_register(node, entry->register_id, 1);
        return;
      }
    }
  }
}
