/* 00429ac0 allocate_binding (READ: bufd_ptrs record of 96 bytes from DAT_004a2b30; ordinal -1, redirect 0) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
SdsSourceBindingCandidate **__cdecl allocate_binding(SdsSourceBindingCandidate **output) __asm__("FUN_00429ac0");

SdsSourceBindingCandidate **__cdecl allocate_binding(SdsSourceBindingCandidate **output)
{
  SdsSourceBindingCandidate *binding; // [esp+Ch] [ebp-4h]

  *output = (SdsSourceBindingCandidate *)bufd_ptrs(ccm1q_ref_004a2b30, 96);
  binding = *output;
  binding->ordinal_index_24 = -1;
  binding->redirect_binding_20 = nullptr;
  return output;
}
