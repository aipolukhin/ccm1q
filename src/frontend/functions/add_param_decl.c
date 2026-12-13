#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *__cdecl add_param_decl(unsigned int parameter_symbol, int parameter_slot);

SdsAction *__cdecl add_param_decl(unsigned int parameter_symbol, int parameter_slot)
{
  SdsAction *parameter_action;
  SdsAction *output;

  alloc_action(&output);
  parameter_action = output;
  output->kind = SDS_ACTION_DECLARE_PARAMETER;
  parameter_action->payload = parameter_symbol;
  *(unsigned int *)(parameter_symbol + 40) = parameter_slot;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
