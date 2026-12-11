/* 0047e6bc init_const_base_register_node (READ: reserve_register_option for a -r register=_const (or _data_const / _const_data) spec: init_operand_record of second_frame_base_node (the const section base) with the register; the value its. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl init_operand_record(int, int) __asm__("FUN_0047e6d8");
extern _UNKNOWN second_frame_base_node __asm__("DAT_004bc7e0");
int __cdecl init_const_base_register_node(int register_index) __asm__("FUN_0047e6bc");

int __cdecl init_const_base_register_node(int register_index)
{
  return init_operand_record((int)&second_frame_base_node, register_index);
}
