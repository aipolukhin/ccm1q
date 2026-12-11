/* 0042b481 cxx_tag_conflicts_with_typedef (READ: IDA looks up the current name in the active class or in the symbol table. It returns 1 for class 99, the typedef conflict reported by parse_type_specifiers.) */
#include "ccm1q_raw.h"
extern BOOL nominal_record_unflagged(void) __asm__("FUN_0042a0a9");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *, char)
    __asm__("FUN_004308cc");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
BOOL __cdecl cxx_tag_conflicts_with_typedef(void) __asm__("FUN_0042b481");

BOOL __cdecl cxx_tag_conflicts_with_typedef(void)
{
  const SdsNominalRecordCandidate *record;
  if (nominal_record_unflagged())
    record = cxx_find_nested_tag(cxx_current_class, 0);
  else
    record = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(4);
  return record && record->record_class_14 == 'c';
}
