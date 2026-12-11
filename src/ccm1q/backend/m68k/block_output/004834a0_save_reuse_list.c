/* 004834a0 save_reuse_list (BINARY_TAG: "; cpytrklist()": a snapshot (head, count 1) of a copy of the reuse list) */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_cpytrklist[] __asm__("s_;_cpytrklist()_004b48a8");
extern char opt_64 __asm__("DAT_004be6a4");
extern SdsReuseEntryCandidate *__cdecl copy_reuse_list(SdsReuseEntryCandidate **head, const SdsReuseEntryCandidate *source_list) __asm__("FUN_00483512");
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern int *__cdecl allocate_block8(int *a1) __asm__("FUN_00429c7b");
SdsCacheSnapshotWrapperCandidate *__cdecl save_reuse_list() __asm__("FUN_004834a0");

SdsCacheSnapshotWrapperCandidate *__cdecl save_reuse_list()
{
  int saved_reference_count; // ecx
  SdsCacheSnapshotWrapperCandidate *allocated_snapshot; // edx
  SdsCacheSnapshotWrapperCandidate *snapshot; // [esp+Ch] [ebp-Ch] BYREF
  SdsReuseEntryCandidate *copy_head; // [esp+10h] [ebp-8h] BYREF
  int reference_count; // [esp+14h] [ebp-4h]

  if ( opt_64 )
    lib_fprintf(asm_output, str_cpytrklist);
  reference_count = 1;
  copy_head = nullptr;
  copy_reuse_list(&copy_head, reuse_entries);
  allocate_block8((int *)&snapshot);
  saved_reference_count = reference_count;
  allocated_snapshot = snapshot;
  snapshot->head = copy_head;
  allocated_snapshot->references = saved_reference_count;
  return snapshot;
}
