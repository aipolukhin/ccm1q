#include "compiler_abi.h"

extern SdsDerivationEntry *cxx_default_function_derivations;
#include "type_queries.h"
SdsDerivationEntry *cxx_default_function_derivation_table(void)
{
  if (!cxx_default_function_derivations)
    cxx_default_function_derivations = implicit_function_derivations();
  return cxx_default_function_derivations;
}
