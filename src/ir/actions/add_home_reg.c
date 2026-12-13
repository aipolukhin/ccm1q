#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern size_t __cdecl lib_strlen(const char *Str);
extern int *__cdecl allocate_action_bytes(int *, short);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern int __cdecl insert_action_at_head(int, unsigned int *, unsigned short);
extern int current_block;
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
SdsAction *__cdecl add_home_reg(unsigned int home_register, char *home_name);

SdsAction *__cdecl add_home_reg(unsigned int home_register, char *home_name)
{
  short name_length;
  SdsAction *home_action;
  SdsAction *new_action;

  alloc_action(&new_action);
  home_action = new_action;
  new_action->kind = SDS_ACTION_VARIABLE_HOME;
  CCM1Q_LOW_U8(home_action->payload) = 1;
  home_action->home_register = home_register;
  name_length = lib_strlen(home_name);
  allocate_action_bytes((int *)&home_action->sequence_or_payload, name_length + 1);
  lib_strcpy((char *)home_action->sequence_or_payload, home_name);
  if ( *home_name == 40 )
    insert_action_at_head(current_block, new_action, 0);
  else
    insert_action_before_tail((unsigned int *)current_block, (int)new_action, 0);
  return new_action;
}
