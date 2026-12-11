/* 0043cb4b cxx_call_or_synthesize_destructor (READ: IDA. Builds a call to a declared destructor or a generated destructor sequence.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record) __asm__("FUN_0043ce36");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_resolve_member_call_arguments(SdsNominalRecordCandidate **, SdsTypeHeaderCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, SdsNominalRecordCandidate *, unsigned int, _DWORD *) __asm__("FUN_00415784");
extern SdsNominalRecordCandidate *diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
extern SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *a2, char a3, BOOL a4, _DWORD *a5) __asm__("FUN_0043c438");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_dtdobj[] __asm__("s_dtdobj_004a6584");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
SdsNodeCandidate *__cdecl cxx_call_or_synthesize_destructor(SdsNodeCandidate *object_expression, SdsTypeHeaderCandidate *type_header, unsigned int destructor_flags, BOOL call_existing_destructor, _DWORD *cleanup_flags) __asm__("FUN_0043cb4b");

SdsNodeCandidate *__cdecl cxx_call_or_synthesize_destructor(
        SdsNodeCandidate *object_expression,
        SdsTypeHeaderCandidate *type_header,
        unsigned int destructor_flags,
        BOOL call_existing_destructor,
        _DWORD *cleanup_flags)
{
  SdsNodeCandidate *hidden_destructor_argument;
  SdsNodeCandidate *resolved_arguments;
  int checked_cleanup;
  SdsNodeCandidate *argument_tree;
  SdsTypeHeaderCandidate destructor_type;
  SdsNodeCandidate *callee_node;
  int call_cleanup_flags;
  SdsNominalRecordCandidate *class_record;
  SdsNominalRecordCandidate *class_destructor;

  call_cleanup_flags = 0;
  class_record = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
  class_destructor = cxx_find_class_destructor(class_record);
  if ( class_destructor )
  {
    copy_words8(&destructor_type, &class_destructor->type_header_18);
    callee_node = make_symbol_value((SdsDerivationEntryCandidate *)class_destructor, &destructor_type, 0);
    hidden_destructor_argument = make_int_constant(destructor_flags);
    resolved_arguments = cxx_resolve_member_call_arguments(
           &class_destructor,
           &callee_node->type_header,
           hidden_destructor_argument,
           object_expression,
           nullptr,
           call_existing_destructor,
           &call_cleanup_flags);
    diagnostic_function_symbol = class_destructor;
    argument_tree = bcall(resolved_arguments, callee_node);
  }
  else
  {
    argument_tree = cxx_synthesize_destructor(class_record, object_expression, destructor_flags, call_existing_destructor, &call_cleanup_flags);
  }
  if ( cleanup_flags )
  {
    *cleanup_flags |= call_cleanup_flags;
  }
  else if ( call_cleanup_flags )
  {
    ccm_template_error(str_dtdobj);
  }
  checked_cleanup = check_const_assignments((int)argument_tree);
  return effects_of(checked_cleanup);
}
