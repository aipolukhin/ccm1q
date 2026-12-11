/* Inverse of init_const_base_register_node (0047e6bc), from its code: init_operand_record of
   second_frame_base_node (the const section's base) with the register given, its value.  So
   the preimages are init_operand_record's with that record: the register the node's +0x1c
   now and the value (inv_init_const_base_register_node_holds: 1 when the node is so set and
   holds the value, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char second_frame_base_node_init[32] __asm__("DAT_004bc7e0");
int inv_init_const_base_register_node_holds(int value)
{
  return inv_init_operand_record_holds(second_frame_base_node_init, value);
}
