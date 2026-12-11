/* 0048389c reuse_list_remove (READ: a reuse entry taken out of its list (with opt_64 a ";Removing:" note) and freed) */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_removing_r_rdmem_used[] __asm__("s_;Removing:_r=%s,_rdmem=%d,_used=_004b4944");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern void __cdecl dump_assembly_expression(const SdsNodeCandidate *) __asm__("FUN_004712e3");
extern int __cdecl flush_stream(FILE *Stream) __asm__("FUN_00491640");
extern char opt_64 __asm__("DAT_004be6a4");
extern SdsReuseEntryCandidate *__cdecl reuse_entry_free(SdsReuseEntryCandidate *entry) __asm__("FUN_004837c5");
int __cdecl reuse_list_remove(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_0048389c");

int __cdecl reuse_list_remove(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry)
{
  struct SdsReuseEntryCandidate *next; // [esp+Ch] [ebp-Ch]
  struct SdsReuseEntryCandidate *previous; // [esp+10h] [ebp-8h]

  if ( opt_64 )
  {
    lib_fprintf(asm_output, str_removing_r_rdmem_used, (&register_names)[entry->register_id], entry->memory_class, entry->dependency_mask);
    dump_assembly_expression(entry->expression);
    flush_stream(asm_output);
  }
  next = entry->next;
  previous = entry->previous;
  if ( entry->next )
    next->previous = previous;
  if ( previous )
    previous->next = next;
  else
    *head = next;
  return (int)reuse_entry_free(entry);
}
