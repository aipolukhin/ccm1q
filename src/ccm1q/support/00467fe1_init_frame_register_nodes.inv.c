/* Inverse of init_frame_register_nodes (00467fe1), from its code: init_operand_record of
   the stack pointer node DAT_004bc720 with 15 and of the frame pointer node DAT_004bc7a0
   with 14, the value the second's (14).  So both nodes now so set and the value 14
   (inv_init_frame_register_nodes_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char stack_pointer_node_init[32] __asm__("DAT_004bc720");
extern unsigned char frame_pointer_node_init[32] __asm__("DAT_004bc7a0");
int inv_init_frame_register_nodes_holds(int value)
{
  return inv_init_operand_record_holds(stack_pointer_node_init, 15) && inv_init_operand_record_holds(frame_pointer_node_init, 14) && value == 14;
}
