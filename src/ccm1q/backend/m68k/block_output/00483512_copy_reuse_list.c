/* 00483512 copy_reuse_list (READ: ";copytlist": each entry of a list copied and pushed) */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_copytlist[] __asm__("s_;_copytlist_004b48b8");
extern char opt_64 __asm__("DAT_004be6a4");
extern SdsReuseEntryCandidate *__cdecl reuse_entry_allocate(void) __asm__("FUN_00483589");
extern SdsReuseEntryCandidate *__cdecl reuse_list_push(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_004835cf");
SdsReuseEntryCandidate *__cdecl copy_reuse_list(SdsReuseEntryCandidate **head, const SdsReuseEntryCandidate *source_list) __asm__("FUN_00483512");

SdsReuseEntryCandidate *__cdecl copy_reuse_list(SdsReuseEntryCandidate **head, const SdsReuseEntryCandidate *source_list)
{
  SdsReuseEntryCandidate *copy_entry; // [esp+Ch] [ebp-8h]
  const SdsReuseEntryCandidate *source_entry; // [esp+10h] [ebp-4h]

  if ( opt_64 )
    lib_fprintf(asm_output, str_copytlist);
  for ( source_entry = source_list; source_entry; source_entry = source_entry->next )
  {
    copy_entry = reuse_entry_allocate();
    qmemcpy(copy_entry, source_entry, sizeof(SdsReuseEntryCandidate));
    reuse_list_push(head, copy_entry);
  }
  return nullptr;
}
