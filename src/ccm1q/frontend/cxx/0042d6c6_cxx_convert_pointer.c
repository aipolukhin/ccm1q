/* 0042d6c6 cxx_convert_pointer (READ: IDA. Converts a pointer expression, including qualifier changes, base subobjects and overloaded function addresses.) */
#include "ccm1q_raw.h"
extern void __cdecl cxx_check_member_function_address(SdsNodeCandidate *, int, int) __asm__("FUN_0042e775");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *, int) __asm__("FUN_0048572d");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486a80");
extern char *__cdecl diagnostic_context_text(int) __asm__("FUN_0040bc27");
extern char __cdecl report_error_with_text(char *, int) __asm__("FUN_0048e270");
extern char str_incompatible_pointer_types[] __asm__("s_%sincompatible_pointer_types_004a5728");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *) __asm__("FUN_0042f5bd");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *) __asm__("FUN_00485c39");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *, unsigned int) __asm__("FUN_004305d4");
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486adc");
extern char str_incompatible_function_pointers[] __asm__("s_%sincompatible_function_pointers_004a580c");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *, unsigned int, unsigned int) __asm__("FUN_00485dc3");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *) __asm__("FUN_004866cd");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *) __asm__("FUN_0048593d");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_004156a5");
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00489c3c");
SdsNodeCandidate *__cdecl cxx_convert_pointer(SdsTypeHeaderCandidate *target_type, SdsNodeCandidate *expression, int argument_index) __asm__("FUN_0042d6c6");

SdsNodeCandidate *__cdecl cxx_convert_pointer(SdsTypeHeaderCandidate *target_type, SdsNodeCandidate *expression, int argument_index)
{
  if ( types_assignable((_DWORD *)target_type, (_DWORD *)&expression->type_header, 16) )
  {
    if ( (expression->opcode == 12 || expression->opcode == 13) && derivation_kind_at(target_type, 1) == 2 )
      cxx_check_member_function_address(expression, argument_index, 0);
    return expression;
  }

  SdsTypeHeaderCandidate target_pointee;
  SdsTypeHeaderCandidate source_pointee;
  ccm_header_base_step(target_type, &target_pointee);
  ccm_header_base_step(&expression->type_header, &source_pointee);
  if ( derivation_has_kind16(&expression->type_header) && !header_is_function(&source_pointee) )
  {
    report_error_with_text(str_incompatible_pointer_types, (int)diagnostic_context_text(argument_index));
    return nullptr;
  }
  if ( ccm_qualifier_test(&target_pointee, 0xc0, 3)
    && types_assignable((_DWORD *)&target_pointee, (_DWORD *)&source_pointee, 32) )
    return backend_convert_expression_type(expression, target_type);
  if ( (target_pointee.kind_qualifiers & 0xc0) != 0 )
  {
    SdsTypeHeaderCandidate unqualified_target;
    copy_words8((unsigned int *)&unqualified_target, (const unsigned int *)&target_pointee);
    unqualified_target.kind_qualifiers &= 0x3f;
    if ( types_assignable((_DWORD *)&unqualified_target, (_DWORD *)&source_pointee, 1) )
      return backend_convert_expression_type(expression, target_type);
  }
  if ( type_base_code(&target_pointee) == 10 && type_base_code(&source_pointee) == 10
    && pointer_targets_compatible(&source_pointee, &target_pointee) )
    return backend_convert_expression_type(expression, target_type);

  if ( header_is_function(&target_pointee) && header_is_function(&source_pointee)
    && (expression->opcode == 12 || expression->opcode == 13) )
  {
    SdsNominalRecordCandidate *overload = (SdsNominalRecordCandidate *)expression->value_or_left_1c;
    while ( overload && !types_assignable((_DWORD *)&overload->type_header_18, (_DWORD *)&target_pointee, 1) )
      overload = cxx_next_same_name_in_scope(overload, 0);
    if ( overload )
    {
      expression->value_or_left_1c = (unsigned int)overload;
      cxx_check_member_function_address(expression, argument_index, 0);
      make_pointer_type(&target_pointee, &expression->type_header);
      return expression;
    }
    report_error_with_text(str_incompatible_function_pointers, (int)diagnostic_context_text(argument_index));
  }
  else if ( derivation_has_kind16(&expression->type_header)
    || (ccm_qualifier_test(&source_pointee, 0x40, 1) && !ccm_qualifier_test(&target_pointee, 0x40, 1))
    || (ccm_qualifier_test(&source_pointee, 0x80, 2) && !ccm_qualifier_test(&target_pointee, 0x80, 2))
    || !header_is_void((_BYTE *)&target_pointee) )
  {
    report_error_with_text(str_incompatible_pointer_types, (int)diagnostic_context_text(argument_index));
  }
  else if ( header_is_function(&source_pointee) )
  {
    const int source_width = backend_type_size_bytes(&expression->type_header);
    if ( source_width > backend_type_size_bytes(target_type) )
      report_error_with_text(str_incompatible_pointer_types, (int)diagnostic_context_text(argument_index));
  }
  return backend_convert_expression_type(expression, target_type);
}
