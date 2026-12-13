#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

int ccm_template_error(char *message);
extern char str_repl_local[];
size_t lib_strlen(const char *text);
unsigned int *allocate_action_bytes(unsigned int *output, int byte_count);
char *lib_strcpy(char *destination, const char *source);

void repl_local(SdsAction *action)
{
  SdsSourceVariableAnalysis *variable = action->parameter;
  if ( !variable )
  {
    ccm_template_error(str_repl_local);
    return;
  }
  if ( variable->storage_class == SDS_SYMBOL_SPLIT_OBJECT && variable->storage_value )
  {
    action->kind = SDS_ACTION_NO_OP;
    return;
  }

  action->kind = SDS_ACTION_VARIABLE_HOME;
  if ( variable->storage_class == SDS_SYMBOL_REGISTER_OBJECT )
  {
    action->home_kind = SDS_HOME_REGISTER;
    action->home_register = variable->storage_value;
  }
  else if ( variable->storage_value )
  {
    action->home_kind = SDS_HOME_FRAME;
    action->home_stack_offset = 0u - variable->storage_value;
  }
  else
  {
    action->home_kind = SDS_HOME_UNUSED;
  }

  size_t name_bytes = lib_strlen(variable->name) + 1;
  allocate_action_bytes(&action->sequence_or_payload, (int)name_bytes);
  lib_strcpy(action->home_name, variable->name);
}
