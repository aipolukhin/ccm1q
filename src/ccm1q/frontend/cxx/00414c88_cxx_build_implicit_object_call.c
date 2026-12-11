/* 00414c88 cxx_build_implicit_object_call (READ: IDA. Builds the callee node, resolves the member call arguments and emits the call.) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl cxx_resolve_member_call_arguments(SdsNominalRecordCandidate **, SdsTypeHeaderCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, SdsNominalRecordCandidate *, unsigned int, _DWORD *) __asm__("FUN_00415784");
extern SdsNominalRecordCandidate *diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
SdsNodeCandidate *__cdecl cxx_build_implicit_object_call(SdsNominalRecordCandidate *method_record, SdsNodeCandidate *object_expression, SdsNodeCandidate *argument_tree, _DWORD *result_flags_address) __asm__("FUN_00414c88");

SdsNodeCandidate *__cdecl cxx_build_implicit_object_call(
        SdsNominalRecordCandidate *method_record,
        SdsNodeCandidate *object_expression,
        SdsNodeCandidate *argument_tree,
        _DWORD *result_flags_address)
{
  SdsTypeHeaderCandidate method_type;
  SdsNodeCandidate *callee_node;

  copy_words8((_DWORD *)&method_type, (_DWORD *)&method_record->type_header_18);
  callee_node = make_symbol_value((SdsDerivationEntryCandidate *)method_record, &method_type, 0);
  argument_tree = cxx_resolve_member_call_arguments(&method_record, &callee_node->type_header, argument_tree, object_expression, 0, 0, result_flags_address);
  diagnostic_function_symbol = method_record;
  return bcall(argument_tree, callee_node);
}
