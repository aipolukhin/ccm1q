/* 004019c5 cxx_base_is_inaccessible (READ: IDA. Tests access to a direct base using the current class and function friendship. Optionally emits the inaccessible base diagnostic.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_has_direct_base_record(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0042fb44");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int __cdecl cxx_has_friend_class(SdsTypeDescriptorCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_00401a86");
extern SdsNominalRecordCandidate *current_function_symbol __asm__("DAT_004bd6a8");
extern int __cdecl cxx_has_friend_function(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_00401afe");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_004857aa");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_text(char *, int) __asm__("FUN_0048e270");
extern char str_base_class_is_not_accessibl[] __asm__("s_base_class_'%s'_is_not_accessibl_004a1088");
int __cdecl cxx_base_is_inaccessible(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_entry, int diagnose) __asm__("FUN_004019c5");

int __cdecl cxx_base_is_inaccessible(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_entry, int diagnose)
{
  if ( cxx_has_direct_base_record(base_entry, derived_class)
    && (cxx_current_class == derived_class
     || (cxx_current_class && cxx_has_friend_class((SdsTypeDescriptorCandidate *)cxx_current_class, derived_class))
     || (current_function_symbol && cxx_has_friend_function(current_function_symbol, derived_class))) )
  {
    return 0;
  }
  if ( diagnose )
  {
    SdsNominalRecordCandidate *base = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_entry->type_header_18);
    const char *base_name = cxx_class_name_text(base);
    report_error_with_text(str_base_class_is_not_accessibl, (int)base_name);
  }
  return 1;
}
