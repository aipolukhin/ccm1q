/* 004566d4 uses_covered (READ: the uses' live definitions in the current record have their targets on the chain) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b86b0 __asm__("DAT_004b86b0");
extern int __cdecl list_contains(_DWORD *a1, int a2) __asm__("FUN_00453dc3");
extern int ccm1q_ref_004b86a8 __asm__("DAT_004b86a8");
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
int __cdecl uses_covered(int definition) __asm__("FUN_004566d4");

int __cdecl uses_covered(int definition)
{
  int current_invariant; // [esp+Ch] [ebp-1Ch]
  int *reaching_definition; // [esp+18h] [ebp-10h]
  int *use; // [esp+20h] [ebp-8h]

  if ( !*(_DWORD *)(definition + 4) && *(_BYTE *)(*(_DWORD *)(definition + 12) + 36) == 7 )
    return 1;
  for ( use = *(int **)(definition + 28); use; use = (int *)*use )
  {
    if ( !use[3] && use[4] && !*((_BYTE *)use + 33) )
    {
      for ( reaching_definition = *(int **)(use[4] + 80); reaching_definition; reaching_definition = (int *)*reaching_definition )
      {
        if ( !*((_BYTE *)reaching_definition + 20) && list_contains((_DWORD *)ccm1q_ref_004b86a8, reaching_definition[3]) && bv_test(*(_DWORD **)(definition + 32), reaching_definition[1]) )
        {
          for ( current_invariant = ccm1q_ref_004b86b0; current_invariant && reaching_definition[4] != current_invariant; current_invariant = *(_DWORD *)(current_invariant + 64) )
            ;
          if ( !current_invariant )
            return 0;
        }
      }
    }
  }
  return 1;
}
