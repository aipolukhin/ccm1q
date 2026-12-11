/* 00467fe1 init_frame_register_nodes (READ: the stack pointer node (register 15) and the frame pointer node (register 14) set up (init_operand_record; begin_unit)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl init_operand_record(void *, int) __asm__("FUN_0047e6d8");
extern _UNKNOWN stack_pointer_node __asm__("DAT_004bc720");
extern _UNKNOWN frame_pointer_node __asm__("DAT_004bc7a0");
int init_frame_register_nodes() __asm__("FUN_00467fe1");

int init_frame_register_nodes()
{
  init_operand_record(&stack_pointer_node, 15);
  return init_operand_record(&frame_pointer_node, 14);
}
