/* 004837e2 reuse_entries_clear (READ: reset both reuse lists (nonzero), or remove every entry and invalidate the scratch-register entries' masks) */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern SdsReuseEntryCandidate *reuse_free_entries __asm__("DAT_004bb8a4");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern unsigned int scratch_registers __asm__("DAT_004bc780");
extern int __cdecl reuse_list_remove(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_0048389c");
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask) __asm__("FUN_00483cf4");
int __cdecl reuse_entries_clear(int reset_pool) __asm__("FUN_004837e2");

int __cdecl reuse_entries_clear(int reset_pool)
{
  if ( reset_pool )
  {
    reuse_entries = nullptr;
    reuse_free_entries = nullptr;
    return 0;
  }

  unsigned int invalidated_scratch_mask = 0;
  for ( SdsReuseEntryCandidate *entry = reuse_entries, *next; entry; entry = next )
  {
    next = entry->next;
    unsigned int mask = register_masks[entry->register_id];
    if ( mask & scratch_registers )
      invalidated_scratch_mask |= mask;
    reuse_list_remove(&reuse_entries, entry);
  }
  if ( invalidated_scratch_mask )
    backend_invalidate_register_mask(invalidated_scratch_mask);

  /* The original either leaves the last next pointer in EAX or loads the
     drained list head in 00483cf4. Both are null. */
  return 0;
}
