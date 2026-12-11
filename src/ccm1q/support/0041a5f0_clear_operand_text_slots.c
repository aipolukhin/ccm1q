/* 0041a5f0 clear_operand_text_slots (READ: the 10 saved operand texts (50 bytes each at DAT_004b71d8, backend_save_operand_text) emptied; the value the last) */
#include "ccm1q_raw.h"
extern _BYTE operand_text_slots[10 * 50] __asm__("DAT_004b71d8");
_BYTE *clear_operand_text_slots() __asm__("FUN_0041a5f0");

_BYTE *clear_operand_text_slots()
{
  _BYTE *last_slot; // eax
  int slot_index; // [esp+Ch] [ebp-8h]
  _BYTE *slot; // [esp+10h] [ebp-4h]

  slot = operand_text_slots;
  for ( slot_index = 0; slot_index < 10; ++slot_index )
  {
    last_slot = slot;
    *slot = 0;
    slot += 50;
  }
  return last_slot;
}
