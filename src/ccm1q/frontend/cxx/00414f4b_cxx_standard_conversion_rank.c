/* 00414f4b cxx_standard_conversion_rank (READ: IDA. Ranks an argument against a parameter type, including promotions, qualifying changes, matching function overloads and accessible base conversions.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486a80");
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *) __asm__("FUN_0042f58d");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486adc");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *) __asm__("FUN_00485c39");
extern BOOL __cdecl type_base_code_is_768(_BYTE *) __asm__("FUN_00485d3e");
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *, unsigned int, unsigned int) __asm__("FUN_00485dc3");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *) __asm__("FUN_0048593d");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_004156a5");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *) __asm__("FUN_004856d0");
extern int __cdecl cxx_integral_promotion_code(SdsTypeHeaderCandidate *) __asm__("FUN_00417717");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *, unsigned int) __asm__("FUN_004305d4");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *) __asm__("FUN_004866cd");
int __cdecl cxx_standard_conversion_rank(SdsTypeHeaderCandidate *argument_type, SdsTypeHeaderCandidate *parameter_type, SdsNodeCandidate *argument) __asm__("FUN_00414f4b");

int __cdecl cxx_standard_conversion_rank(SdsTypeHeaderCandidate *argument_type, SdsTypeHeaderCandidate *parameter_type, SdsNodeCandidate *argument)
{
  enum { NO_CONVERSION = 0, EXACT_MATCH = 1, QUALIFICATION_MATCH = 2, PROMOTION = 3, OTHER_CONVERSION = 4 };
  const int null_constant = argument && argument->opcode == 8
    && (argument->type_header.kind_qualifiers & 0xf) == 4 && !argument->value_or_left_1c;
  int has_reference = 0;
  SdsTypeHeaderCandidate actual;
  SdsTypeHeaderCandidate expected;
  SdsTypeHeaderCandidate scratch;

  if ( derivation_has_kind8(argument_type) )
  {
    has_reference = 1;
    ccm_header_base_step(argument_type, &actual);
  }
  else
    copy_words8((unsigned int *)&actual, (const unsigned int *)argument_type);

  if ( type_base_code_is_768((_BYTE *)&actual) )
  {
    ccm_header_base_step(&actual, &scratch);
    make_pointer_type(&scratch, &actual);
  }
  else if ( header_is_function(&actual) )
  {
    copy_words8((unsigned int *)&scratch, (const unsigned int *)&actual);
    make_pointer_type(&scratch, &actual);
    if ( argument && argument->opcode == 19 )
      argument = (SdsNodeCandidate *)argument->value_or_left_1c;
  }
  if ( derivation_has_kind8(parameter_type) )
  {
    has_reference = 1;
    ccm_header_base_step(parameter_type, &expected);
  }
  else
    copy_words8((unsigned int *)&expected, (const unsigned int *)parameter_type);

  if ( types_assignable((_DWORD *)&actual, (_DWORD *)&expected, 1) )
    return EXACT_MATCH;
  if ( (ccm_qualifier_test(&expected, 0xc0, 3) || ccm_qualifier_test(&actual, 0xc0, 3))
    && types_assignable((_DWORD *)&actual, (_DWORD *)&expected, 16) )
    return has_reference ? QUALIFICATION_MATCH : EXACT_MATCH;
  if ( type_base_code(&actual) == 10 )
  {
    if ( has_reference && type_base_code(&expected) == 10 && pointer_targets_compatible(&actual, &expected) )
      return OTHER_CONVERSION;
    return NO_CONVERSION;
  }
  if ( !ccm_derivation_kind(&expected) )
  {
    if ( ccm_derivation_kind(&actual) )
      return NO_CONVERSION;
    if ( cxx_integral_promotion_code(&actual) == (expected.kind_qualifiers & 0x2f) )
      return PROMOTION;
    const int expected_base_code = type_base_code(&expected);
    return expected_base_code == 10 || expected_base_code == 9 ? NO_CONVERSION : OTHER_CONVERSION;
  }
  if ( !ccm_derivation_kind(&actual) && (ccm_derivation_kind(&expected) & 0x14) != 0 )
    return null_constant ? OTHER_CONVERSION : NO_CONVERSION;

  SdsTypeHeaderCandidate actual_target;
  SdsTypeHeaderCandidate expected_target;
  if ( (ccm_derivation_kind(&actual) & 4) == 0 || (ccm_derivation_kind(&expected) & 4) == 0 )
  {
    if ( (ccm_derivation_kind(&actual) & 0x10) == 0 || (ccm_derivation_kind(&expected) & 0x10) == 0 )
      return NO_CONVERSION;
    ccm_header_base_step(&actual, &actual_target);
    ccm_header_base_step(&expected, &expected_target);
    if ( argument && header_is_function(&actual_target) && header_is_function(&expected_target)
      && (argument->opcode == 12 || argument->opcode == 13) )
    {
      SdsNominalRecordCandidate *overload = (SdsNominalRecordCandidate *)argument->value_or_left_1c;
      while ( overload && !types_assignable((_DWORD *)&overload->type_header_18, (_DWORD *)&expected_target, 9) )
        overload = cxx_next_same_name_in_scope(overload, 0);
      return overload ? EXACT_MATCH : NO_CONVERSION;
    }
    if ( ccm_qualifier_test(&expected_target, 0xc0, 3)
      && types_assignable((_DWORD *)&expected_target, (_DWORD *)&actual_target, 32) )
      return QUALIFICATION_MATCH;
    if ( types_assignable((_DWORD *)&actual_target, (_DWORD *)&expected_target, 9)
      && pointer_targets_compatible(&expected, &actual) )
      return OTHER_CONVERSION;
    return NO_CONVERSION;
  }

  ccm_header_base_step(&actual, &actual_target);
  ccm_header_base_step(&expected, &expected_target);
  if ( argument && header_is_function(&actual_target) && header_is_function(&expected_target)
    && (argument->opcode == 12 || argument->opcode == 13) )
  {
    SdsNominalRecordCandidate *overload = (SdsNominalRecordCandidate *)argument->value_or_left_1c;
    while ( overload && !types_assignable((_DWORD *)&overload->type_header_18, (_DWORD *)&expected_target, 1) )
      overload = cxx_next_same_name_in_scope(overload, 0);
    return overload ? EXACT_MATCH : NO_CONVERSION;
  }
  if ( ccm_qualifier_test(&expected_target, 0xc0, 3)
    && types_assignable((_DWORD *)&expected_target, (_DWORD *)&actual_target, 32) )
    return QUALIFICATION_MATCH;
  if ( (expected_target.kind_qualifiers & 0xc0) != 0 )
  {
    copy_words8((unsigned int *)&scratch, (const unsigned int *)&expected_target);
    scratch.kind_qualifiers &= 0x3f;
    if ( types_assignable((_DWORD *)&scratch, (_DWORD *)&actual_target, 1) )
      return QUALIFICATION_MATCH;
  }
  if ( type_base_code(&actual_target) == 10 && type_base_code(&expected_target) == 10
    && pointer_targets_compatible(&actual_target, &expected_target) )
    return OTHER_CONVERSION;
  if ( ccm_qualifier_test(&actual_target, 0x40, 1) && !ccm_qualifier_test(&expected_target, 0x40, 1) )
    return NO_CONVERSION;
  if ( ccm_qualifier_test(&actual_target, 0x80, 2) && !ccm_qualifier_test(&expected_target, 0x80, 2) )
    return NO_CONVERSION;
  if ( !header_is_void((_BYTE *)&expected_target) )
    return NO_CONVERSION;
  if ( header_is_function(&actual_target) )
  {
    const int expected_width = backend_type_size_bytes(&expected);
    if ( expected_width < backend_type_size_bytes(&actual) )
      return NO_CONVERSION;
  }
  return OTHER_CONVERSION;
}
