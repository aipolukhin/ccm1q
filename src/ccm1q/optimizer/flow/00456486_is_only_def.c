/* 00456486 is_only_def (BINARY_TAG: string is_only_def) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl first_live_use(int) __asm__("FUN_00456636");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_is_only_def[] __asm__("s_is_only_def_004a7c64");
extern int __cdecl list_contains(_DWORD *a1, int a2) __asm__("FUN_00453dc3");
extern int ccm1q_ref_004b86a8 __asm__("DAT_004b86a8");
extern char str_is_only_def_2[] __asm__("s_is_only_def-2_004a7c70");
extern _DWORD __cdecl bit_exclusive(int, unsigned int bit_index, _DWORD) __asm__("FUN_00456598");
BOOL __cdecl is_only_def(int item) __asm__("FUN_00456486");

BOOL __cdecl is_only_def(int item)
{
  int definition_use; // [esp+10h] [ebp-14h]
  int definition_owner; // [esp+14h] [ebp-10h]
  int index_chunk; // [esp+1Ch] [ebp-8h]
  int *related_definition; // [esp+20h] [ebp-4h]

  definition_use = first_live_use(item);
  if ( !definition_use )
    ccm_template_error(str_is_only_def);
  definition_owner = *(_DWORD *)(definition_use + 16);
  for ( related_definition = *(int **)(definition_owner + 80); related_definition; related_definition = (int *)*related_definition )
  {
    if ( !*((_BYTE *)related_definition + 20) && related_definition[4] != item && list_contains((_DWORD *)ccm1q_ref_004b86a8, related_definition[3]) )
      return 0;
  }
  index_chunk = *(_DWORD *)(definition_use + 28);
  if ( !index_chunk || *(_DWORD *)(index_chunk + 4) != 1 )
    ccm_template_error(str_is_only_def_2);
  return bit_exclusive(definition_owner, *(_DWORD *)(index_chunk + 8), *(_DWORD *)(ccm1q_ref_004b86a8 + 12)) != 0;
}
