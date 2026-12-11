/* 00421496 ccm_make_register_load (READ: ASSIGN(REG r, node)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern int __cdecl make_register_node(int, _DWORD *) __asm__("FUN_00455541");
extern int __cdecl make_node(char a1, int a2, int a3, int a4) __asm__("FUN_0040b6ba");
int __cdecl ccm_make_register_load(int expression, int register_index) __asm__("FUN_00421496");

int __cdecl ccm_make_register_load(int expression, int register_index)
{
  int register_node; // [esp+Ch] [ebp-Ch]
  SdsTypeHeaderCandidate transfer_type; // [esp+10h] [ebp-8h] BYREF

  copy_words8((_DWORD *)&transfer_type, (const _DWORD *)expression);
  register_node = make_register_node(register_index, (_DWORD *)&transfer_type);
  return make_node(51, register_node, expression, (int)&transfer_type);
}
