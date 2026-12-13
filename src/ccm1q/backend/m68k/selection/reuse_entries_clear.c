#include "compiler_abi.h"
extern SdsReuseEntry *reuse_entries;
extern SdsReuseEntry *reuse_free_entries;
extern unsigned int register_masks[24];
extern unsigned int scratch_registers;
extern int __cdecl reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask);
int __cdecl reuse_entries_clear(int reset_pool);

int __cdecl reuse_entries_clear(int reset_pool)
{
  if ( reset_pool )
  {
    reuse_entries = 0;
    reuse_free_entries = 0;
    return 0;
  }

  unsigned int invalidated_scratch_mask = 0;
  for ( SdsReuseEntry *entry = reuse_entries, *next; entry; entry = next )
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
     drained list head in backend_invalidate_register_mask. Both are null. */
  return 0;
}
