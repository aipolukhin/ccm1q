/* Inverse of place_new_label (00454de0), from its code: a new label symbol of the class
   (new_label_symbol) put in the current block (DAT_004bd66c) by a label action
   (add_label_action), the value the symbol.  So the value is new_label_symbol's symbol of
   the class (its inverse) and the current block's tail's previous action the label action
   of it (add_label_action's inverse): inv_place_new_label_holds, 1 when so, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_new_label __asm__("DAT_004bd66c");
int inv_place_new_label_holds(int symbol_class, unsigned int *value)
{
  const unsigned int *action = (const unsigned int *)((const unsigned int *)current_block_new_label[5])[1], *previous;
  unsigned int payload;
  int got_class, named;
  InvInternalSymbol created;
  return action && inv_add_label_action(current_block_new_label, action, &payload, &previous) && payload == (unsigned int)value
         && inv_new_label_symbol(value, &got_class, &named, &created) && (got_class & 255) == (symbol_class & 255) && named == (symbol_class == 43);
}
