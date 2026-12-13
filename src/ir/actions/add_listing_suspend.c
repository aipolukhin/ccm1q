#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *add_listing_suspend();

SdsAction *add_listing_suspend()
{
  SdsAction *output;

  alloc_action(&output);
  output->kind = SDS_ACTION_LISTING_SUSPEND;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
