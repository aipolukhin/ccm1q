#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
size_t lib_strlen(const char *Str);
char *lib_strcpy(char *Destination, const char *Source);


SdsAction *add_home_reg(unsigned int home_register, const char *home_name)
{
  short name_length;
  SdsAction *home_action;
  SdsAction *new_action;

  alloc_action(&new_action);
  home_action = new_action;
  new_action->kind = SDS_ACTION_VARIABLE_HOME;
  home_action->home_kind = SDS_HOME_REGISTER;
  home_action->home_register = home_register;
  name_length = lib_strlen(home_name);
  home_action->home_name = allocate_action_text(name_length + 1);
  lib_strcpy(home_action->home_name, home_name);
  if ( *home_name == '(' )
    insert_action_at_head((SdsBasicBlock *)current_block, new_action, 0);
  else
    insert_action_before_tail((SdsBasicBlock *)current_block, new_action, 0);
  return new_action;
}
