#include "compiler_abi.h"
extern int __cdecl new_label_symbol(int);
extern SdsAction *__cdecl add_label_action(unsigned int *, unsigned int);
extern int current_block;
unsigned int __cdecl place_new_label(int symbol_class);

unsigned int __cdecl place_new_label(int symbol_class)
{
  unsigned int label;

  label = new_label_symbol(symbol_class);
  add_label_action((unsigned int *)current_block, label);
  return label;
}
