/* 0048395c invalidate_flagged_expressions (READ: reuse entries whose expression has a flagged node removed) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_inveflag_eflag_0x[] __asm__("s_inveflag(_eflag_=_0x%x_004b496c");
extern char opt_37 __asm__("DAT_004be677");
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern char str_inveflag[] __asm__("s_inveflag_-->_%s_004b4984");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern int __cdecl reuse_list_remove(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_0048389c");
extern int __cdecl count_flagged_nodes(SdsNodeCandidate *node, __int16 node_flags) __asm__("FUN_00420c5a");
SdsReuseEntryCandidate *__cdecl invalidate_flagged_expressions(__int16 node_flags) __asm__("FUN_0048395c");

SdsReuseEntryCandidate *__cdecl invalidate_flagged_expressions(__int16 node_flags)
{
  SdsReuseEntryCandidate *result; // eax
  SdsReuseEntryCandidate *next; // [esp+Ch] [ebp-Ch]
  SdsReuseEntryCandidate *entry; // [esp+14h] [ebp-4h]

  if ( opt_37 )
    lib_printf(str_inveflag_eflag_0x, (unsigned __int16)node_flags);
  result = reuse_entries;
  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    if ( count_flagged_nodes(entry->expression, node_flags) )
    {
      if ( opt_37 )
        lib_printf(str_inveflag, (&register_names)[entry->register_id]);
      reuse_list_remove(&reuse_entries, entry);
    }
    result = next;
  }
  return result;
}
