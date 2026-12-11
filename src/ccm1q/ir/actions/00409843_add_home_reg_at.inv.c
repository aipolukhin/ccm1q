/* Inverse of add_home_reg_at (00409843), from its code: a new action (alloc_action: +0x0c,
   +0x10 0, flags 4) of kind 10, subtype (+0x18 byte) 1, the register at +0x1c, a copy of
   the name (allocate_action_bytes, strcpy) at +0x20, put in place (ins_action2, no owner
   flags); the action the value.  So the action gives the arguments: the register, the name
   (*name: the copy, equal text), the owner and handle those under which ins_action2 put it
   there (inv_ins_action2).  1, or 0 when the action is not such.  inv_add_home_reg_at_action reads
   the kinds of add_home_frame_at (2) and add_home_dead_at (5) too. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_home_reg_at_action(const unsigned char *owner, const unsigned char *handle, const unsigned char *action, int subtype, unsigned int *argument, const char **name)
{
  *argument = *(const unsigned int *)(action + 0x1c), *name = *(const char *const *)(action + 0x20);
  return action[0x15] == 10 && action[0x18] == subtype && !*(const unsigned int *)(action + 0x0c) && !*(const unsigned int *)(action + 0x10)
         && action[0x14] == 4 && *name && inv_ins_action2(owner, handle, action, 0);
}

int inv_add_home_reg_at(const unsigned char *owner, const unsigned char *handle, const unsigned char *action, unsigned int *register_id, const char **name)
{
  return inv_add_home_reg_at_action(owner, handle, action, 1, register_id, name);
}
