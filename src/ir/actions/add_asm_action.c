#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "inline_assembly.h"

extern char has_inline_asm;
SdsAction **alloc_action(SdsAction **output);
unsigned int *new_item(int, int);
unsigned int insert_action_before_tail(int, SdsAction *, int);
SdsAction *add_asm_action(int block, SdsAsmTextRecord *first_text_record, SdsAsmTextRecord *last_text_record)
{
  SdsAction *action;
  SdsAction *output;

  has_inline_asm = 1;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_INLINE_ASSEMBLY;
  action->first_asm_text_record = first_text_record;
  action->last_asm_text_record = last_text_record;
  action->source_statement = (SdsSourceStatement *)new_item(block, (int)output);
  insert_action_before_tail(block, output, 56);
  return output;
}
