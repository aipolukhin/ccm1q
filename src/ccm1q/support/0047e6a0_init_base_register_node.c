/* 0047e6a0 init_base_register_node (READ: the base register node DAT_004bc750 (copied by make_symbol_reference) set up for the register given (init_operand_record; options file third frame)) */
#include "ccm1q_raw.h"
extern int __cdecl init_operand_record(int, int) __asm__("FUN_0047e6d8");
extern _UNKNOWN base_register_node __asm__("DAT_004bc750");
int __cdecl init_base_register_node(int register_id) __asm__("FUN_0047e6a0");

int __cdecl init_base_register_node(int register_id)
{
  return init_operand_record((int)&base_register_node, register_id);
}
