/* 00428dcf cxx_call_or_synthesize_copy (READ: IDA. Calls a matching copy operation or synthesizes the required memberwise copy.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_assignment(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d9fc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_constructor(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041daf6");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int a1, unsigned int a2) __asm__("FUN_00414a34");
extern _DWORD __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *record) __asm__("FUN_0042fd14");
extern int ccm1q_ref_004bdc44 __asm__("DAT_004bdc44");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_for_class_is_not_accessi[] __asm__("s_%s_for_class_'%s'_is_not_accessi_004a5124");
extern char str_assignment_operator_004a50fc[] __asm__("s_assignment_operator_004a50fc");
extern char str_copy_constructor_004a5110[] __asm__("s_copy_constructor_004a5110");
extern SdsNodeCandidate *__cdecl cxx_call_with_implicit_object(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_00414c62");
extern SdsNodeCandidate *__cdecl cxx_synthesize_copy_operation(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *a2, SdsNodeCandidate *type_header, int a4, int a5) __asm__("FUN_004281c1");
extern _DWORD __cdecl cxx_copy_stable_object_expression(SdsNodeCandidate *) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
SdsNodeCandidate *__cdecl cxx_call_or_synthesize_copy(SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object, SdsTypeHeaderCandidate *type_header, unsigned int copy_flags, int assignment_operation, int access_checked) __asm__("FUN_00428dcf");

SdsNodeCandidate *__cdecl cxx_call_or_synthesize_copy(
        SdsNodeCandidate *destination_object,
        SdsNodeCandidate *source_object,
        SdsTypeHeaderCandidate *type_header,
        unsigned int copy_flags,
        int assignment_operation,
        int access_checked)
{
  SdsNodeCandidate *stable_destination;
  SdsNodeCandidate *hidden_constructor_argument;
  char *class_name;
  int checked_copy;
  SdsNodeCandidate *copy_expression;
  SdsNominalRecordCandidate *descriptor;
  SdsNominalRecordCandidate *copy_operation;
  SdsNodeCandidate *destination_lvalue;
  SdsNodeCandidate *stable_source;

  descriptor = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
  if ( assignment_operation )
    copy_operation = cxx_find_copy_assignment(descriptor);
  else
    copy_operation = cxx_find_copy_constructor(descriptor);
  if ( copy_operation )
  {
    if ( !assignment_operation && cxx_has_virtual_base(descriptor) )
    {
      hidden_constructor_argument = make_int_constant(copy_flags);
      source_object = cxx_prepend_call_argument((unsigned int)hidden_constructor_argument, (unsigned int)source_object);
    }
    if ( !access_checked && (copy_operation->flags_08 & 0x800) != 0 )
    {
      if ( ccm1q_ref_004bdc44 )
      {
        ccm1q_ref_004bdc44 = 2;
      }
      else
      {
        class_name = cxx_class_name_text(descriptor);
        report_error_with_two_texts(
          str_for_class_is_not_accessi,
          (int)&str_assignment_operator_004a50fc[(str_copy_constructor_004a5110 - str_assignment_operator_004a50fc) & ((assignment_operation != 0) - 1)],
          (int)class_name);
      }
    }
    copy_expression = cxx_call_with_implicit_object((int)copy_operation, (int)destination_object, source_object);
  }
  else
  {
    copy_expression = cxx_synthesize_copy_operation(descriptor, destination_object, source_object, copy_flags, assignment_operation);
    if ( !copy_expression )
    {
      stable_destination = (SdsNodeCandidate *)cxx_copy_stable_object_expression(destination_object);
      destination_lvalue = make_indirection(stable_destination);
      stable_source = (SdsNodeCandidate *)cxx_copy_stable_object_expression(source_object);
      copy_expression = make_assignment(51, destination_lvalue, stable_source);
    }
  }
  checked_copy = check_const_assignments((int)copy_expression);
  return effects_of(checked_copy);
}
