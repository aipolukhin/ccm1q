#include "compiler_abi.h"
extern void *__cdecl lib_memcpy(void *, const void *Src, size_t Size);
void *__cdecl copy_derivations(void *destination, void *source, int entry_count);

void *__cdecl copy_derivations(void *destination, void *source, int entry_count)
{
  return lib_memcpy(destination, source, 8 * entry_count);
}
