#include "compiler_abi.h"
#include "ir_action_codes.h"
extern char has_inline_asm;
extern SdsAction **alloc_action(SdsAction **output);
extern unsigned int *new_item(int, int);
extern unsigned int insert_action_before_tail(int, SdsAction *, int);
SdsAction *add_asm_action(int block, unsigned int first_text_record, unsigned int last_text_record)
{
  SdsAction *action;
  SdsAction *output;

  has_inline_asm = 1;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_INLINE_ASSEMBLY;
  action->payload = first_text_record;
  action->last_asm_text_record = last_text_record;
  action->source_statement = (SdsSourceStatement *)new_item(block, (int)output);
  insert_action_before_tail(block, output, 56);
  return output;
}
