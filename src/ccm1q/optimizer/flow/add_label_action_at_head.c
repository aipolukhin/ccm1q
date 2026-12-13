#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern unsigned int __cdecl insert_action_at_head(int, SdsAction *, unsigned int);
SdsAction *__cdecl add_label_action_at_head(int block, unsigned int label_symbol);

SdsAction *__cdecl add_label_action_at_head(int block, unsigned int label_symbol)
{
  SdsAction *label_action;
  SdsAction *output;

  alloc_action(&output);
  label_action = output;
  output->kind = SDS_ACTION_SOURCE_LABEL;
  label_action->payload = label_symbol;
  insert_action_at_head(block, output, 0);
  return output;
}
