#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
SdsAction *__cdecl add_label_action(unsigned int *block, unsigned int label_symbol);

SdsAction *__cdecl add_label_action(unsigned int *block, unsigned int label_symbol)
{
  SdsAction *label_action;
  SdsAction *output;

  alloc_action(&output);
  label_action = output;
  output->kind = SDS_ACTION_SOURCE_LABEL;
  label_action->payload = label_symbol;
  insert_action_before_tail(block, (int)output, 0);
  return output;
}
