/* 0042991e alloc_action (READ: allocates an action record) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b38 __asm__("DAT_004a2b38");
SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");

SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output)
{
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-4h]

  *output = (SdsCompilerActionCandidate *)bufd_ptrs(ccm1q_ref_004a2b38, 44);
  action = *output;
  action->polymorphic_0c = 0;
  action->polymorphic_10 = 0;
  action->flags_14 = 4;
  return output;
}
