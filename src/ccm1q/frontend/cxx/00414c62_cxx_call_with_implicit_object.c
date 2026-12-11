/* 00414c62 cxx_call_with_implicit_object (READ: IDA. Builds a member call through the implicit-object wrapper with its optional argument flags cleared.) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl cxx_build_implicit_object_call(SdsNominalRecordCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, _DWORD *) __asm__("FUN_00414c88");
SdsNodeCandidate *__cdecl cxx_call_with_implicit_object(SdsNominalRecordCandidate *method_record, SdsNodeCandidate *object_expression, SdsNodeCandidate *argument_tree) __asm__("FUN_00414c62");

SdsNodeCandidate *__cdecl cxx_call_with_implicit_object(SdsNominalRecordCandidate *method_record, SdsNodeCandidate *object_expression, SdsNodeCandidate *argument_tree)
{
  return cxx_build_implicit_object_call(method_record, object_expression, argument_tree, nullptr);
}
