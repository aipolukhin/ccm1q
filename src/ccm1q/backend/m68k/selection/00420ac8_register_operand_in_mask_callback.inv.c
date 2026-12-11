/* Inverse of register_operand_in_mask_callback (00420ac8), from its code: for a node of
   the classes 0x84 whose left operand is a REG of a register (not -1) whose mask meets
   wanted_register_mask, register_mask_used becomes 1; other nodes leave it.  So a
   matching node leaves the flag 1, before any (2); another leaves it as it was (1); 0
   when the flag is not one the call leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int register_mask_used_inverse __asm__("DAT_004b74c4");
extern unsigned int wanted_register_mask_inverse __asm__("DAT_004b74c8");
extern unsigned int register_masks_operand[24] __asm__("DAT_004bc490");
extern char backend_opcode_class_flags_operand[98] __asm__("DAT_004bd5a0");

int inv_register_operand_in_mask_callback(const InvNode *node)
{
  const InvNode *operand;
  int match = 0;
  if ( backend_opcode_class_flags_operand[(signed char)node->opcode_0a] & 0x84 )
  {
    operand = (const InvNode *)node->left_1c;
    match = operand->opcode_0a == 10 && (int)operand->left_1c != -1 && (register_masks_operand[operand->left_1c] & wanted_register_mask_inverse);
  }
  if ( match )
    return register_mask_used_inverse == 1 ? 2 : 0;
  return 1;
}
