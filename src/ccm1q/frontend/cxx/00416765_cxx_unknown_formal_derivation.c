/* 00416765 cxx_unknown_formal_derivation (READ: IDA. Lazily creates the derivation and formal descriptor used when a call has no resolved prototype.) */
#include "ccm1q_raw.h"
extern __int16 push_numbered_scope() __asm__("FUN_0047b2a5");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern int ccm1q_ref_004b7188 __asm__("DAT_004b7188");
extern int ccm1q_ref_004b7178 __asm__("DAT_004b7178");
int cxx_unknown_formal_derivation(void) __asm__("FUN_00416765");

int cxx_unknown_formal_derivation(void)
{
  int formal_derivation;
  int first_formal;
  int end_formal;

  if ( !ccm1q_ref_004b7178 )
  {
    push_numbered_scope();
    ccm_create_internal_symbol(&first_formal, nullptr, 114, 0);
    ccm_create_internal_symbol(&end_formal, nullptr, 115, 0);
    advance_counter();
    *(_DWORD *)(end_formal + 8) |= 8u;
    *(_DWORD *)(first_formal + 8) |= 8u;
    *(_DWORD *)(first_formal + 4) = 0x80000000;
    allocate_derivation_table(&ccm1q_ref_004b7188, 1);
    formal_derivation = ccm1q_ref_004b7188;
    *(_DWORD *)ccm1q_ref_004b7188 = 2;
    *(_DWORD *)(formal_derivation + 4) = first_formal;
    ccm1q_ref_004b7178 = 1;
  }
  return ccm1q_ref_004b7188;
}
