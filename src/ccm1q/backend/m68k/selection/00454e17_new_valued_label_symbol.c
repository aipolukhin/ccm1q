/* 00454e17 new_valued_label_symbol (READ: like new_label_symbol: an internal label symbol of the class with its +0x0c value and the token position) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern char ccm1q_ref_004a7ba0[4] __asm__("DAT_004a7ba0");
extern int token_position __asm__("DAT_004be4d4");
extern char labels_used __asm__("DAT_004bd6f8");
int __cdecl new_valued_label_symbol(int label_value, int symbol_class) __asm__("FUN_00454e17");

int __cdecl new_valued_label_symbol(int label_value, int symbol_class)
{
  int symbol; // [esp+Ch] [ebp-8h]
  int symbol_out; // [esp+10h] [ebp-4h] BYREF

  symbol = *ccm_create_internal_symbol(&symbol_out, symbol_class == 43 ? ccm1q_ref_004a7ba0 : nullptr, symbol_class, 0);
  *(_DWORD *)(symbol + 12) = label_value;
  *(_WORD *)(symbol + 18) = token_position;
  labels_used = 1;
  return symbol_out;
}
