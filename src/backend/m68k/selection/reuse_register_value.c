#include "compiler_abi.h"
#include "register_reuse.h"
#include "expression_operands.h"
#include "compiler_operators.h"

extern SdsReuseEntry *reuse_entries;
extern int compare_saw_volatile;
int claim_reused_register(int, short, int);
void reuse_register_value(SdsExpression *expression)
{

  if ( reuse_entries && (backend_opcode_class_flags[(signed char)expression->opcode] & EXPR_CLASS_LEAF) == 0 )
  {
    for ( SdsReuseEntry *entry = reuse_entries; entry; entry = entry->next )
    {
      compare_saw_volatile = 0;
      if ( same_expression(expression, entry->expression) && !compare_saw_volatile )
      {
        claim_reused_register((int)expression, entry->register_id, 1);
        return;
      }
    }
  }
}
