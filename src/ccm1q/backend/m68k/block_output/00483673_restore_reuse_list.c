/* 00483673 restore_reuse_list (BINARY_TAG: "settrklist": the reuse list freed and restored from a snapshot (taken or copied)) */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern SdsReuseEntryCandidate *__cdecl reuse_entry_free(SdsReuseEntryCandidate *entry) __asm__("FUN_004837c5");
extern SdsReuseEntryCandidate *__cdecl copy_reuse_list(SdsReuseEntryCandidate **head, const SdsReuseEntryCandidate *source_list) __asm__("FUN_00483512");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_settrklist[] __asm__("s_settrklist_004b48ec");
extern char opt_64 __asm__("DAT_004be6a4");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_settrklist_theass_regs_0x[] __asm__("s_;settrklist:_theass.regs_=_0x%lx_004b48f8");
extern int registers_taken __asm__("DAT_004bdc24");
extern char str_settrklist_r_rdmem_use[] __asm__("s_;settrklist:_r=%s,_rdmem=%d,_use_004b491c");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern void __cdecl dump_assembly_expression(const SdsNodeCandidate *) __asm__("FUN_004712e3");
extern int __cdecl flush_stream(FILE *Stream) __asm__("FUN_00491640");
int __cdecl restore_reuse_list(SdsCacheSnapshotWrapperCandidate *snapshot) __asm__("FUN_00483673");

int __cdecl restore_reuse_list(SdsCacheSnapshotWrapperCandidate *snapshot)
{
  int result; // eax
  SdsReuseEntryCandidate *next; // [esp+10h] [ebp-8h]
  SdsReuseEntryCandidate *printed_next; // [esp+10h] [ebp-8h]
  SdsReuseEntryCandidate *entry; // [esp+14h] [ebp-4h]
  SdsReuseEntryCandidate *printed; // [esp+14h] [ebp-4h]

  for ( entry = reuse_entries; entry; entry = next )
  {
    next = entry->next;
    reuse_entry_free(entry);
  }
  reuse_entries = nullptr;
  if ( snapshot->references > 0 )
  {
    if ( snapshot->references == 1 )
    {
      reuse_entries = snapshot->head;
      snapshot->references = 0;
    }
    else
    {
      copy_reuse_list(&reuse_entries, snapshot->head);
      --snapshot->references;
    }
  }
  else
  {
    ccm_template_error(str_settrklist);
  }
  result = opt_64;
  if ( opt_64 )
  {
    lib_fprintf(asm_output, str_settrklist_theass_regs_0x, registers_taken);
    for ( printed = reuse_entries; printed; printed = printed_next )
    {
      printed_next = printed->next;
      lib_fprintf(asm_output, str_settrklist_r_rdmem_use, (&register_names)[printed->register_id], printed->memory_class, printed->dependency_mask);
      dump_assembly_expression(printed->expression);
    }
    return flush_stream(asm_output);
  }
  return result;
}
