#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **);

size_t lib_strlen(const char *);
char *lib_strcpy(char *destination, const char *source);

SdsAction *add_home_arg(int argument_offset, const char *home_name)
{
  SdsAction *action;
  alloc_action(&action);
  action->kind = SDS_ACTION_VARIABLE_HOME;
  action->home_kind = SDS_HOME_ARGUMENT;
  action->home_stack_offset = argument_offset;
  action->home_name = allocate_action_text((int)(lib_strlen(home_name) + 1));
  lib_strcpy(action->home_name, home_name);
  insert_action_before_tail((SdsBasicBlock *)current_block, action, 0);
  return action;
}
