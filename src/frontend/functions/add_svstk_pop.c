#include "compiler_abi.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);

SdsAction *add_svstk_pop(int block, int before_action)
{
  SdsAction *output;

  alloc_action(&output);
  output->kind = SDS_ACTION_RESTORE_CODEGEN_CONTEXT;
  insert_action_before((SdsBasicBlock *)block, (SdsAction *)before_action, output, 8u);
  return output;
}
