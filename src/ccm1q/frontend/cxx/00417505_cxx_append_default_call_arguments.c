/* 00417505 cxx_append_default_call_arguments (READ: IDA. Copies missing default argument expressions into the call and recreates their saved parameter scope.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");
extern SdsNameListBlock *cxx_default_argument_fragments __asm__("DAT_004bd250");
extern int default_argument_count __asm__("DAT_004bd248");
extern SdsNameListBlock *cxx_default_argument_scope_markers __asm__("DAT_004bd244");
extern int __cdecl cxx_copy_saved_argument_parameters(SdsNominalRecordCandidate *a1) __asm__("FUN_004077cd");
extern SdsNodeCandidate *__cdecl cxx_copy_saved_argument_tree(_DWORD *a1, SdsNominalRecordCandidate *a2, SdsNominalRecordCandidate **a3) __asm__("FUN_004075e0");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
SdsNodeCandidate *__cdecl cxx_append_default_call_arguments(SdsNodeCandidate *argument_tree, int formal_index, int formal_count, SdsTypeHeaderCandidate *function_type) __asm__("FUN_00417505");

SdsNodeCandidate *__cdecl cxx_append_default_call_arguments(
        SdsNodeCandidate *argument_tree,
        int formal_index,
        int formal_count,
        SdsTypeHeaderCandidate *function_type)
{
  SdsNominalRecordCandidate **active_formals;
  SdsNominalRecordCandidate *saved_formals;
  int default_slot;
  _DWORD *saved_expression;
  SdsNodeCandidate *default_expression;
  SdsNominalRecordCandidate *cursor;

  cursor = cxx_find_formal_parameter(formal_index, function_type, 8u);
  while ( formal_index < formal_count )
  {
    default_slot = cursor->default_argument_slot_12;
    saved_expression = (_DWORD *)get_compiler_list_entry(cxx_default_argument_fragments, default_slot, default_argument_count, 0);
    saved_formals = (SdsNominalRecordCandidate *)get_compiler_list_entry(
                                        cxx_default_argument_scope_markers,
                                        default_slot,
                                        default_argument_count,
                                        0);
    active_formals = (SdsNominalRecordCandidate **)cxx_copy_saved_argument_parameters(saved_formals);
    default_expression = cxx_copy_saved_argument_tree(saved_expression, saved_formals, active_formals);
    if ( argument_tree )
      argument_tree = make_node(0x32u, (unsigned int)argument_tree, (unsigned int)default_expression, default_expression);
    else
      argument_tree = default_expression;
    next_parameter_record(&cursor, &cursor);
    ++formal_index;
  }
  return argument_tree;
}
