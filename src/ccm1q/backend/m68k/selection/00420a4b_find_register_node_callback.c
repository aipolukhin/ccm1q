/* 00420a4b find_register_node_callback (READ: a REG node of the wanted register becomes the found node) */
#include "ccm1q_raw.h"
extern int found_register_node __asm__("DAT_004b74d4");
extern int wanted_register_node_value __asm__("DAT_004b74dc");
void __cdecl find_register_node_callback(SdsNodeCandidate *node) __asm__("FUN_00420a4b");

void __cdecl find_register_node_callback(SdsNodeCandidate *node)
{
  if ( node->opcode == 10 && node->value_or_left_1c == wanted_register_node_value )
    found_register_node = (int)node;
}
