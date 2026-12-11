/* 00426824 cxx_build_constructor_call (READ: IDA. Builds and checks a constructor call, adding the virtual base argument for classes that require it.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *) __asm__("FUN_0041d94f");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *, int, SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int, SdsTypeHeaderCandidate *, int) __asm__("FUN_00401411");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int, unsigned int) __asm__("FUN_00414a34");
extern int __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *) __asm__("FUN_0042fd14");
extern SdsNodeCandidate *__cdecl cxx_call_with_implicit_object(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_00414c62");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern int __cdecl effects_of(int) __asm__("FUN_0040b97b");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_text(char *, int) __asm__("FUN_0048e270");
extern char str_no_constructor_defined_for_class[] __asm__("s_no_constructor_defined_for_class_004a4ee8");
SdsNodeCandidate *__cdecl cxx_build_constructor_call(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access) __asm__("FUN_00426824");

SdsNodeCandidate *__cdecl cxx_build_constructor_call(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access)
{
  SdsNominalRecordCandidate *constructor = first_constructor_record(class_record);
  if ( !constructor )
  {
    report_error_with_text(str_no_constructor_defined_for_class, (int)cxx_class_name_text(class_record));
    return nullptr;
  }
  if ( check_access )
    cxx_check_member_access(constructor, 0, class_record, nullptr, 0, nullptr, 0);
  if ( cxx_has_virtual_base(class_record) )
  {
    SdsNodeCandidate *base_argument = make_int_constant(virtual_base_argument);
    arguments = cxx_prepend_call_argument((unsigned int)base_argument, (unsigned int)arguments);
  }
  SdsNodeCandidate *call = cxx_call_with_implicit_object(constructor, object_address, arguments);
  int checked_call = check_const_assignments((int)call);
  return (SdsNodeCandidate *)effects_of(checked_call);
}
