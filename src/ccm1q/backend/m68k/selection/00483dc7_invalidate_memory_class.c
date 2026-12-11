/* 00483dc7 invalidate_memory_class (READ: reuse entries with a memory class (aliasing the written class with opt_2a) removed) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_invmem_tc[] __asm__("s_invmem_(_tc_=_%d_)_004b49c0");
extern char opt_37 __asm__("DAT_004be677");
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char str_tcode_track_en_type_trktc[] __asm__("s_tcode(_&track->en->type_|_trktc_)_004b49d4");
extern int __cdecl reuse_list_remove(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_0048389c");
extern char opt_2a __asm__("DAT_004be66a");
extern int __cdecl chkalias(int, int) __asm__("FUN_00483ea9");
int __cdecl invalidate_memory_class(int write_type_class) __asm__("FUN_00483dc7");

int __cdecl invalidate_memory_class(int write_type_class)
{
  int result; // eax
  int next; // [esp+Ch] [ebp-Ch]
  SdsReuseEntryCandidate *entry; // [esp+14h] [ebp-4h]

  if ( opt_37 )
    lib_printf(str_invmem_tc, write_type_class);
  result = (int)reuse_entries;
  for ( entry = reuse_entries; entry; entry = (SdsReuseEntryCandidate *)next )
  {
    next = (int)entry->next;
    if ( entry->memory_class && (!opt_2a || chkalias(write_type_class, entry->memory_class)) )
    {
      if ( opt_37 )
      {
        dump_expression_node((int)entry->expression);
        lib_printf(str_tcode_track_en_type_trktc, entry->memory_class);
      }
      reuse_list_remove(&reuse_entries, entry);
    }
    result = next;
  }
  return result;
}
