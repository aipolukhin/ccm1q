#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_action_part_pool;
SdsAction **__cdecl alloc_action(SdsAction **output);

SdsAction **__cdecl alloc_action(SdsAction **output)
{
  SdsAction *action;

  *output = (SdsAction *)bufd_ptrs(ccm1q_ref_action_part_pool, 44);
  action = *output;
  action->source_statement = 0;
  action->emission_label = 0;
  action->flags = 4;
  return output;
}
