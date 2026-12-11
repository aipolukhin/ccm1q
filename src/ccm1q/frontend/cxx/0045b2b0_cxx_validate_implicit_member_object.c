/* 0045b2b0 cxx_validate_implicit_member_object (READ: IDA. Checks whether a class member reference has a usable implicit object and reports a missing object.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_no_object_for_member[] __asm__("s_no_object_for_member_'%s'_004a80c0");
extern char identifier_text __asm__("DAT_004be4e0");
int __cdecl cxx_validate_implicit_member_object(SdsNominalRecordCandidate *member_record) __asm__("FUN_0045b2b0");

int __cdecl cxx_validate_implicit_member_object(SdsNominalRecordCandidate *member_record)
{
  if ( (member_record->flags_08 & 0x400) != 0 )
    return 0;
  if ( (member_record->flags_08 & 0x2000000) != 0 && !header_is_function(&member_record->type_header_18) )
    return 1;
  if ( cxx_explicit_scope
    || header_is_function(&member_record->type_header_18)
    || cxx_class_depth.depth == name_lookup_cache.depth && cxx_this_symbol() )
  {
    return 0;
  }
  report_error_with_text(str_no_object_for_member, (int)&identifier_text);
  return 1;
}
