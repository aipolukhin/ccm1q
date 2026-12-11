/* 00427ba6 cxx_call_or_synthesize_constructor (READ: IDA. Uses the declared constructor when present and otherwise builds the default constructor body.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern _DWORD __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *record) __asm__("FUN_0042fd14");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern SdsNodeCandidate *__cdecl cxx_call_with_implicit_object(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_00414c62");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern _DWORD __cdecl cxx_synthesize_default_constructor(SdsNominalRecordCandidate *descriptor, int, unsigned int) __asm__("FUN_00427d8e");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
SdsNodeCandidate *__cdecl cxx_call_or_synthesize_constructor(int object_expression, SdsTypeHeaderCandidate *type_header, unsigned int constructor_mode) __asm__("FUN_00427ba6");

SdsNodeCandidate *__cdecl cxx_call_or_synthesize_constructor(int object_expression, SdsTypeHeaderCandidate *type_header, unsigned int constructor_mode)
{
  int checked_expression;
  int synthesized_initializer;
  SdsNodeCandidate *virtual_base_mode;
  int constructor_call;
  SdsNominalRecordCandidate *descriptor;
  SdsNominalRecordCandidate *member_record;

  descriptor = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
  member_record = first_constructor_record(descriptor);
  if ( member_record )
  {
    virtual_base_mode = nullptr;
    if ( cxx_has_virtual_base(descriptor) )
      virtual_base_mode = make_int_constant(constructor_mode);
    cxx_check_member_access(member_record, 0, descriptor, nullptr, 0, nullptr, 0);
    constructor_call = cxx_call_with_implicit_object((int)member_record, object_expression, virtual_base_mode);
    checked_expression = check_const_assignments(constructor_call);
  }
  else
  {
    synthesized_initializer = cxx_synthesize_default_constructor(descriptor, object_expression, constructor_mode);
    checked_expression = check_const_assignments(synthesized_initializer);
  }
  return effects_of(checked_expression);
}
