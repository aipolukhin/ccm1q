/* 0047b41a reset_symbol_tables (READ: object mode, saved bytes, scope stack, internal symbols and identifier buckets reset; the symbol, node and derivation pools emptied (vfree) and restarted with a first block) */
#include "ccm1q_raw.h"
extern char object_mode __asm__("DAT_004b9cc4");
extern int saved_register_bytes __asm__("DAT_004b9918");
extern int object_mode_depth __asm__("DAT_004b9960");
extern int scope_stack_base __asm__("DAT_004b9cc0");
extern int reset_scope_stack(void) __asm__("FUN_0047b504");
extern int internal_symbol_head __asm__("DAT_004bcc28");
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern int identifier_buckets[256] __asm__("DAT_004bc820");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *symbol_pool __asm__("DAT_004a2b24");
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *node_pool __asm__("DAT_004a2b28");
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern void *ccm1q_ref_004a2b2c __asm__("DAT_004a2b2c");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *, int) __asm__("FUN_004297e0");
extern int clear_derivation_cache() __asm__("FUN_00437ac0");
int reset_symbol_tables() __asm__("FUN_0047b41a");

int reset_symbol_tables()
{
  int i; // [esp+Ch] [ebp-Ch]
  SdsNodeCandidate *output; // [esp+14h] [ebp-4h] BYREF

  object_mode = 0;
  saved_register_bytes = 0;
  object_mode_depth = 0;
  scope_stack_base = 0;
  reset_scope_stack();
  internal_symbol_head = 0;
  internal_symbol_tail = 0;
  for ( i = 0; i < 256; ++i )
    identifier_buckets[i] = 0;
  vfree((char *)symbol_pool, 0);
  output = (SdsNodeCandidate *)bufd_ptrs(symbol_pool, 52);
  vfree((char *)node_pool, 0);
  node_allocate(&output);
  vfree((char *)ccm1q_ref_004a2b2c, 0);
  allocate_derivation_table(&output, 1);
  return clear_derivation_cache();
}
