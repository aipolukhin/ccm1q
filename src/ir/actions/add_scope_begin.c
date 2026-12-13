#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *add_scope_begin();

SdsAction *add_scope_begin()
{
  SdsAction *output;

  alloc_action(&output);
  output->kind = SDS_ACTION_SCOPE_BEGIN;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
