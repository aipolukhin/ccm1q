/* 00453610 find_loops (BINARY_TAG: phase "Finding Loops") */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004bd610 __asm__("DAT_004bd610");
extern _DWORD __cdecl find_back_edges(_DWORD *) __asm__("FUN_004536a4");
_DWORD *__cdecl find_loops(_DWORD *first_block) __asm__("FUN_00453610");

_DWORD *__cdecl find_loops(_DWORD *first_block)
{
  _DWORD *result; // eax
  _DWORD *tree_root; // [esp+10h] [ebp-4h]
  _DWORD *block; // [esp+10h] [ebp-4h]

  ccm1q_ref_004bd610 = 0;
  for ( tree_root = first_block; tree_root; tree_root = (_DWORD *)tree_root[21] )
    find_back_edges(tree_root);
  result = first_block;
  for ( block = first_block; block; block = (_DWORD *)*block )
  {
    if ( block[34] )
      block[35] = *(_DWORD *)(block[34] + 20);
    result = (_DWORD *)*block;
  }
  return result;
}
