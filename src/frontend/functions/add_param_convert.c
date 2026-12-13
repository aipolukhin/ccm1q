#include "compiler_abi.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
int insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *add_param_convert(void)
{
  SdsAction *output;

  alloc_action(&output);
  output->kind = SDS_ACTION_CONVERT_PARAMETER;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0x18u);
  return output;
}
