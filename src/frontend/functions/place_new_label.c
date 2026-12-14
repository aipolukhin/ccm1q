#include "compiler_abi.h"
#include "flow_labels.h"
#include "flow_blocks.h"

SdsSymbol *place_new_label(int symbol_class)
{
  SdsSymbol *label;

  label = new_label_symbol(symbol_class);
  add_label_action(current_block, label);
  return label;
}
