/* Inverse of add_home_dead_at (004099d0), from its code: add_home_reg_at's action with
   subtype 5 (dead), +0x1c not set (the pool's).  So the action gives the name
   (inv_add_home_reg_at_action). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_home_dead_at(const unsigned char *owner, const unsigned char *handle, const unsigned char *action, const char **name)
{
  unsigned int unset;
  return inv_add_home_reg_at_action(owner, handle, action, 5, &unset, name);
}
