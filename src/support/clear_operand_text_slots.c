#include "compiler_abi.h"
extern unsigned char operand_text_slots[10 * 50];
unsigned char *clear_operand_text_slots();

unsigned char *clear_operand_text_slots()
{
  unsigned char *last_slot;
  int slot_index;
  unsigned char *slot;

  slot = operand_text_slots;
  for ( slot_index = 0; slot_index < 10; ++slot_index )
  {
    last_slot = slot;
    *slot = 0;
    slot += 50;
  }
  return last_slot;
}
