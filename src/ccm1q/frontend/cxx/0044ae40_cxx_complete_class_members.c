/* 0044ae40 cxx_complete_class_members (READ: IDA. Reverses the saved class lists, completes default arguments and inline methods, and restores the surrounding lookup state.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int cxx_saved_member_positions[16] __asm__("DAT_004b8620");
extern SdsNameListBlock *cxx_class_scopes[16] __asm__("DAT_004bcc90");
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head) __asm__("FUN_0043208d");
extern SdsNominalRecordCandidate *cxx_function_record __asm__("DAT_004bdc18");
extern int __cdecl cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern void __cdecl cxx_complete_class_default_arguments(SdsNominalRecordCandidate *) __asm__("FUN_0044af23");
extern void __cdecl cxx_emit_class_inline_bodies(SdsNominalRecordCandidate *) __asm__("FUN_0044b3e2");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
SdsNominalRecordCandidate *__cdecl cxx_complete_class_members(SdsNominalRecordCandidate *class_record) __asm__("FUN_0044ae40");

SdsNominalRecordCandidate *__cdecl cxx_complete_class_members(SdsNominalRecordCandidate *class_record)
{
  for ( int depth = 0; depth < 16; ++depth )
  {
    cxx_saved_member_positions[depth] = 0;
    if ( cxx_class_scopes[depth] )
      cxx_class_scopes[depth] = reverse_symbol_list_blocks(cxx_class_scopes[depth]);
  }
  SdsNominalRecordCandidate *saved_context = cxx_function_record;
  SdsClassLookupState saved_scopes;
  cxx_copy_lookup_state(&saved_scopes, &cxx_class_depth);
  cxx_class_depth.depth = 0;

  cxx_complete_class_default_arguments(class_record);
  cxx_emit_class_inline_bodies(class_record);

  cxx_copy_lookup_state(&cxx_class_depth, &saved_scopes);
  cxx_current_class = cxx_class_depth.depth ? cxx_class_depth.scopes[0] : nullptr;
  cxx_function_record = saved_context;
  return saved_context;
}
