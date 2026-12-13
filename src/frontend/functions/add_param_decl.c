#include "compiler_abi.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
int insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *add_param_decl(SdsSourceVariableAnalysis *parameter, int parameter_slot)
{
  SdsAction *parameter_action;
  SdsAction *output;

  alloc_action(&output);
  parameter_action = output;
  output->kind = SDS_ACTION_DECLARE_PARAMETER;
  parameter_action->parameter = parameter;
  parameter->parameter_offset = parameter_slot;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
