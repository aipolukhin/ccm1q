#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern unsigned int *__cdecl new_item(int, int);
extern unsigned int __cdecl insert_action_before_tail(int, SdsAction *, unsigned int);
int __cdecl add_entry_action(int entry_block);

int __cdecl add_entry_action(int entry_block)
{
  SdsAction *entry_action;
  SdsAction *output;

  alloc_action(&output);
  entry_action = output;
  output->kind = SDS_ACTION_FUNCTION_ENTRY;
  entry_action->source_statement = (SdsSourceStatement *)new_item(entry_block, (int)output);
  return insert_action_before_tail(entry_block, output, 0);
}
