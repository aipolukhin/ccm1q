/* 004291b8 copy_derivations (READ: make_pointer_type: count 8-byte derivation entries (memcpy)) */
#include "ccm1q_raw.h"
extern void *__cdecl lib_memcpy(void *, const void *Src, size_t Size) __asm__("FID_conflict:_memcpy__at_004975a0");
void *__cdecl copy_derivations(void *destination, void *source, int entry_count) __asm__("FUN_004291b8");

void *__cdecl copy_derivations(void *destination, void *source, int entry_count)
{
  return lib_memcpy(destination, source, 8 * entry_count);
}
