/* 00415752 cxx_resolve_member_call (READ: IDA. Forwards the selected declaration, callee type, argument tree, implicit object and call flags to 00415784, with no result-flags output.) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl cxx_resolve_member_call_arguments(SdsNominalRecordCandidate **selected_symbol, SdsTypeHeaderCandidate *callee_type, SdsNodeCandidate *argument_tree, SdsNodeCandidate *object_expression, SdsNominalRecordCandidate *implicit_base_record, unsigned int call_flags, _DWORD *result_flags) __asm__("FUN_00415784");
SdsNodeCandidate *__cdecl cxx_resolve_member_call(SdsNominalRecordCandidate **selected_symbol, SdsTypeHeaderCandidate *callee_type, SdsNodeCandidate *argument_tree, SdsNodeCandidate *object_expression, SdsNominalRecordCandidate *implicit_base_record, unsigned int call_flags) __asm__("FUN_00415752");

SdsNodeCandidate *__cdecl cxx_resolve_member_call(
                SdsNominalRecordCandidate **selected_symbol,
                SdsTypeHeaderCandidate *callee_type,
                SdsNodeCandidate *argument_tree,
                SdsNodeCandidate *object_expression,
                SdsNominalRecordCandidate *implicit_base_record,
                unsigned int call_flags)
{
    /* Operator lookup and ordinary calls share the same ranking and binding. */
    return cxx_resolve_member_call_arguments(
                      selected_symbol,
                      callee_type,
                      argument_tree,
                      object_expression,
                      implicit_base_record,
                      call_flags,
                      nullptr);
}
