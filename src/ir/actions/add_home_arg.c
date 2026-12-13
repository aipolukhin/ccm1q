#include "compiler_abi.h"
#include "ir_action_codes.h"

extern SdsAction **__cdecl alloc_action(SdsAction **);
extern unsigned int *__cdecl allocate_action_bytes(unsigned int *result_slot, int byte_count);
extern int __cdecl insert_action_before_tail(unsigned int *block, int action, unsigned short flags);
extern size_t __cdecl lib_strlen(const char *);
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern SdsBasicBlock *current_block;

SdsAction *__cdecl add_home_arg(int argument_offset, const char *home_name);

SdsAction *__cdecl add_home_arg(int argument_offset, const char *home_name)
{
  SdsAction *action;
  alloc_action(&action);
  action->kind = SDS_ACTION_VARIABLE_HOME;
  CCM1Q_LOW_U8(action->payload) = 3;
  action->home_stack_offset = argument_offset;
  allocate_action_bytes(&action->sequence_or_payload, (int)(lib_strlen(home_name) + 1));
  lib_strcpy((char *)action->sequence_or_payload, home_name);
  insert_action_before_tail((unsigned int *)current_block, (int)action, 0);
  return action;
}
