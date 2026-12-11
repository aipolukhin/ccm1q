/* 00431d90 cxx_record_pending_name (READ: IDA. Looks up an identifier outside the innermost class and adds a resolved symbol if its name is absent from the pending list.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **, int *, int *, void *, char) __asm__("FUN_00431460");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern SdsNominalRecordCandidate *__cdecl find_identifier_in_record_list(const void *) __asm__("FUN_00431e23");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *, SdsNameListBlock **) __asm__("FUN_00431f0b");
void *__cdecl cxx_record_pending_name(SdsNameListBlock **pending) __asm__("FUN_00431d90");

void *__cdecl cxx_record_pending_name(SdsNameListBlock **pending)
{
  SdsClassLookupState search;
  cxx_copy_lookup_state(&search, &cxx_class_depth);
  if ( search.depth )
    --search.depth;

  SdsTypeHeaderCandidate *path;
  int status;
  int inherited_access;
  SdsNominalRecordCandidate *symbol = cxx_find_in_lookup_scopes(&path, &status, &inherited_access, &search, 2);
  if ( !symbol )
    symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(1);
  if ( !symbol )
    return nullptr;

  SdsNominalRecordCandidate *previous = find_identifier_in_record_list(*pending);
  if ( previous )
    return previous;
  return append_symbol_to_block_list(symbol, pending);
}
