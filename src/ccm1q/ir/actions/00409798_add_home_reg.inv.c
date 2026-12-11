/* Inverse of add_home_reg (00409798), from its code: a new action (alloc_action) of kind 10,
   its +0x18 byte 1 (a register home), +0x1c the register, +0x20 a copy of the name
   (allocate_action_bytes of its length + 1, lib_strcpy); inserted at the head of
   current_block when the name begins with '(' (insert_action_at_head), else before its tail
   (insert_action_before_tail: its next the tail); the value the action.  So the action gives
   back the register and the name, and the place it was put (inv_add_home_reg_holds: 1 when
   the value is such an action for them in current_block, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int current_block_home __asm__("DAT_004bd66c");
int inv_add_home_reg_holds(unsigned int home_register, const char *home_name, const unsigned char *value)
{
  const unsigned int *block = (const unsigned int *)current_block_home;
  if ( !value || value[0x15] != 10 || value[0x18] != 1 || *(const unsigned int *)(value + 0x1c) != home_register
       || !*(const char *const *)(value + 0x20) || strcmp(*(const char *const *)(value + 0x20), home_name) )
    return 0;
  /* (its place: the block's head (+0x10) for a '(' name, else just before its tail (+0x14): the action's next) */
  if ( !block )
    return 0;
  return home_name[0] == '(' ? block[4] == (unsigned int)value : *(const unsigned int *)value == block[5];
}
