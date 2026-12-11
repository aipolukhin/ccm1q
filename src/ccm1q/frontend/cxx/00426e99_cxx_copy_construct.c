/* 00426e99 cxx_copy_construct (READ: IDA. Transfers an existing class temporary when possible, otherwise constructs or copies the object into the destination.) */
#include "ccm1q_raw.h"
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00489c3c");
extern int __cdecl cxx_is_class_temporary(const SdsNodeCandidate *) __asm__("FUN_0043aa66");
extern void __cdecl cxx_unqueue_temporary_destructor(SdsNominalRecordCandidate *) __asm__("FUN_0043bf84");
extern SdsNodeCandidate *__cdecl cxx_replace_symbol_in_expression(SdsNodeCandidate *, const SdsNominalRecordCandidate *, SdsNodeCandidate *, int *) __asm__("FUN_00407454");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_constructor(SdsNominalRecordCandidate *) __asm__("FUN_0041daf6");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *, unsigned int, unsigned int) __asm__("FUN_00485dc3");
extern SdsNominalRecordCandidate *__cdecl cxx_find_const_copy_overload(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int) __asm__("FUN_0041e5cf");
extern SdsNodeCandidate *__cdecl cxx_build_constructor_call(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, unsigned int, int) __asm__("FUN_00426824");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_text(char *, int) __asm__("FUN_0048e270");
extern char str_no_copy_constructors_for_ac[] __asm__("s_no_copy_constructors_for_'%s'_ac_004a4f10");
extern int __cdecl cxx_passes_class_copy(const SdsTypeHeaderCandidate *) __asm__("FUN_0041dbe8");
extern int __cdecl cxx_copy_stable_object_expression(int) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int, _BYTE *, SdsNodeCandidate *) __asm__("FUN_0040f033");
extern int __cdecl ccm1q_construct_49_50(int, _BYTE *, _BYTE *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl cxx_synthesize_copy_operation(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, int, int) __asm__("FUN_004281c1");
SdsNodeCandidate *__cdecl cxx_copy_construct(SdsNodeCandidate *destination_address, SdsNodeCandidate *source_expression) __asm__("FUN_00426e99");

SdsNodeCandidate *__cdecl cxx_copy_construct(SdsNodeCandidate *destination_address, SdsNodeCandidate *source_expression)
{
  SdsTypeHeaderCandidate *source_type = &source_expression->type_header;
  if ( !destination_address )
  {
    SdsTypeHeaderCandidate destination_type;
    make_pointer_type(source_type, &destination_type);
    SdsNodeCandidate *null_pointer = make_int_constant(0);
    destination_address = backend_convert_expression_type(null_pointer, &destination_type);
  }
  if ( cxx_is_class_temporary(source_expression) )
  {
    SdsNodeCandidate *indirection = (SdsNodeCandidate *)source_expression->value_hi_or_right_20;
    SdsNodeCandidate *symbol_expression = (SdsNodeCandidate *)indirection->value_or_left_1c;
    SdsNominalRecordCandidate *temporary = (SdsNominalRecordCandidate *)symbol_expression->value_or_left_1c;
    SdsNodeCandidate *initialization = (SdsNodeCandidate *)source_expression->value_or_left_1c;
    int replaced;
    cxx_unqueue_temporary_destructor(temporary);
    return cxx_replace_symbol_in_expression(initialization, temporary, destination_address, &replaced);
  }

  SdsNominalRecordCandidate *class_record = (SdsNominalRecordCandidate *)struct_descriptor(source_type);
  SdsNominalRecordCandidate *copy_constructor = cxx_find_copy_constructor(class_record);
  if ( copy_constructor )
  {
    if ( !ccm_qualifier_test(source_type, 0x40, 1) || cxx_find_const_copy_overload(copy_constructor, class_record, 0) )
      return cxx_build_constructor_call(class_record, destination_address, source_expression, 0, 1);
    report_error_with_text(str_no_copy_constructors_for_ac, (int)cxx_class_name_text(class_record));
    return make_int_constant(0);
  }
  if ( destination_address->opcode == 8 )
    destination_address = nullptr;
  else if ( !cxx_passes_class_copy(source_type) )
  {
    SdsNodeCandidate *lvalue = (SdsNodeCandidate *)cxx_copy_stable_object_expression((int)destination_address);
    SdsNodeCandidate *destination = make_indirection(lvalue);
    SdsNodeCandidate *assignment = make_assignment(51, (_BYTE *)destination, source_expression);
    return (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)assignment, (_BYTE *)destination_address);
  }
  return cxx_synthesize_copy_operation(class_record, destination_address, source_expression, 0, 0);
}
