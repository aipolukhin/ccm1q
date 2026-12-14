#include "compiler_abi.h"
#include "type_queries.h"

void *lib_memcpy(void *, const void *Src, size_t Size);
void copy_derivations(SdsDerivationEntry *destination, const SdsDerivationEntry *source, int entry_count)
{
  lib_memcpy(destination, source, sizeof(*source) * entry_count);
}
