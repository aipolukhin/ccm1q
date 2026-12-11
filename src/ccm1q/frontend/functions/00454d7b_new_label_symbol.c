/* 00454d7b new_label_symbol (READ: new label symbol) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern char ccm1q_ref_004a7b9c[4] __asm__("DAT_004a7b9c");
extern int token_position __asm__("DAT_004be4d4");
extern char labels_used __asm__("DAT_004bd6f8");
int __cdecl new_label_symbol(int symbol_class) __asm__("FUN_00454d7b");

int __cdecl new_label_symbol(int symbol_class)
{
  int label_symbol; // [esp+Ch] [ebp-8h]
  int label_address; // [esp+10h] [ebp-4h] BYREF

  label_symbol = *ccm_create_internal_symbol(&label_address, symbol_class == 43 ? ccm1q_ref_004a7b9c : nullptr, symbol_class, 0);
  *(_DWORD *)(label_symbol + 12) = 0;
  if ( symbol_class != 80 )
  {
    *(_WORD *)(label_symbol + 18) = token_position;
    labels_used = 1;
  }
  return label_address;
}
