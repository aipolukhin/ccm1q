#include "compiler_abi.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
int insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *add_listing_suspend(void)
{
  SdsAction *output;

  alloc_action(&output);
  output->kind = SDS_ACTION_LISTING_SUSPEND;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
