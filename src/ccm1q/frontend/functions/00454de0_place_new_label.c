/* 00454de0 place_new_label (READ: new label placed as an action) */
#include "ccm1q_raw.h"
extern int __cdecl new_label_symbol(int a1) __asm__("FUN_00454d7b");
extern SdsCompilerActionCandidate *__cdecl add_label_action(_DWORD *a1, unsigned int a2) __asm__("FUN_00408411");
extern int current_block __asm__("DAT_004bd66c");
unsigned int __cdecl place_new_label(int symbol_class) __asm__("FUN_00454de0");

unsigned int __cdecl place_new_label(int symbol_class)
{
  unsigned int label; // [esp+Ch] [ebp-4h]

  label = new_label_symbol(symbol_class);
  add_label_action((_DWORD *)current_block, label);
  return label;
}
