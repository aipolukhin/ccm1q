#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **alloc_action(SdsAction **output);
extern int insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *add_local_decl(unsigned int local_symbol)
{
  SdsAction *action;
  SdsAction *output;

  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DECLARE_LOCAL;
  action->payload = local_symbol;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
