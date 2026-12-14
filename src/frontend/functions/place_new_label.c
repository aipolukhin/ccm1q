#include "compiler_abi.h"
#include "flow_blocks.h"

int new_label_symbol(int);
SdsAction *add_label_action(unsigned int *, unsigned int);
unsigned int place_new_label(int symbol_class)
{
  unsigned int label;

  label = new_label_symbol(symbol_class);
  add_label_action((unsigned int *)current_block, label);
  return label;
}
