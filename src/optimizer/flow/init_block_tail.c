#include "compiler_abi.h"
#include "options_file.h"
#include "ir_action_codes.h"
extern int save_action_context(int, unsigned int *);
extern int restore_action_context(int, unsigned int *);
extern SdsAction **alloc_action(SdsAction **output);
extern unsigned int *new_item(int, int);
SdsAction *init_block_tail(int block)
{
  unsigned int *tail_item;
  SdsAction *result;
  unsigned int saved_context[3];
  SdsAction *tail_action;
  int block_with_tail;
  SdsAction *output;

  if ( compiler_options.refresh_block_tail_context )
  {
    save_action_context(block, saved_context);
    restore_action_context(block, saved_context);
  }
  alloc_action(&output);
  tail_action = output;
  output->next = 0;
  tail_action->previous = 0;
  tail_action->kind = SDS_ACTION_BLOCK_TAIL;
  tail_item = new_item(block, (int)output);
  tail_action->source_statement = (SdsSourceStatement *)tail_item;
  block_with_tail = block;
  *(unsigned int *)(block + 16) = output;
  result = output;
  *(unsigned int *)(block_with_tail + 20) = output;
  return result;
}
