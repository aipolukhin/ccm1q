#include "compiler_abi.h"
extern SdsDerivationEntry *cxx_default_function_derivations;
extern unsigned int *implicit_function_derivations(void);
SdsDerivationEntry *__cdecl cxx_default_function_derivation_table(void);

SdsDerivationEntry *__cdecl cxx_default_function_derivation_table(void)
{
  if (!cxx_default_function_derivations)
    cxx_default_function_derivations = (SdsDerivationEntry *)implicit_function_derivations();
  return cxx_default_function_derivations;
}
