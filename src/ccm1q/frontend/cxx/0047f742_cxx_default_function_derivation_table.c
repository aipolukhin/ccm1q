/* 0047f742 cxx_default_function_derivation_table (READ: IDA 0047f748–0047f764 caches implicit_function_derivations for the current C++ unit. Callers store EAX in type-header derivation tables.) */
#include "ccm1q_raw.h"
extern SdsDerivationEntryCandidate *cxx_default_function_derivations __asm__("DAT_004b9d0c");
extern _DWORD *implicit_function_derivations(void) __asm__("FUN_004395d0");
SdsDerivationEntryCandidate *__cdecl cxx_default_function_derivation_table(void) __asm__("FUN_0047f742");

SdsDerivationEntryCandidate *__cdecl cxx_default_function_derivation_table(void)
{
  if (!cxx_default_function_derivations)
    cxx_default_function_derivations = (SdsDerivationEntryCandidate *)implicit_function_derivations();
  return cxx_default_function_derivations;
}
