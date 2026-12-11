/* 00420ac8 register_operand_in_mask_callback (READ: the flag set for a node of classes 0x84 whose left REG operand's mask meets the wanted mask) */
#include "ccm1q_raw.h"
extern int register_mask_used __asm__("DAT_004b74c4");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int wanted_register_mask __asm__("DAT_004b74c8");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl register_operand_in_mask_callback(SdsNodeCandidate *node) __asm__("FUN_00420ac8");

void __cdecl register_operand_in_mask_callback(SdsNodeCandidate *node)
{
  unsigned int operand; // [esp+Ch] [ebp-4h]

  if ( (backend_opcode_class_flags[(char)node->opcode] & 0x84) != 0 )
  {
    operand = node->value_or_left_1c;
    if ( *(_BYTE *)(operand + 10) == 10
      && *(_DWORD *)(operand + 28) != -1
      && (register_masks[*(_DWORD *)(operand + 28)] & wanted_register_mask) != 0 )
    {
      register_mask_used = 1;
    }
  }
}
