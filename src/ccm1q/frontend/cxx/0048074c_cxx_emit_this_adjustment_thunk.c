/* 0048074c cxx_emit_this_adjustment_thunk (READ: IDA. Builds the adjustment-helper call for a method symbol and compiles it as a synthesized function.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_dovfthk[] __asm__("s_dovfthk_004ae998");
extern char str_this_adj[] __asm__("s__this_adj_004ae9a0");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern __int16 push_numbered_scope() __asm__("FUN_0047b2a5");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char str_adjustment_helper_first_parameter[4] __asm__("DAT_004ae9ac");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern char str_adjustment_helper_second_parameter[8] __asm__("DAT_004ae9b0");
extern SdsDerivationEntryCandidate *__cdecl cxx_default_function_derivation_table() __asm__("FUN_0047f742");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern unsigned int __cdecl mark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043581d");
extern int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class) __asm__("FUN_00434d80");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl convert_call_argument(SdsNodeCandidate *argument_tree, int *argument_bytes, void **formal_cursor, int *argument_ordinal) __asm__("FUN_0040c4c5");
extern int __cdecl parameter_bytes(SdsNominalRecordCandidate *) __asm__("FUN_00488125");
extern SdsNodeCandidate *cxx_saved_adjustment_expression __asm__("DAT_004b9ce0");
extern SdsNodeCandidate *__cdecl make_typed_node(int opcode, SdsNodeCandidate *left, SdsNodeCandidate *right, unsigned int auxiliary24, SdsTypeHeaderCandidate *result_type) __asm__("FUN_0040b773");
extern char __cdecl cxx_compile_synthesized_function(int, int, SdsNominalRecordCandidate *, SdsDerivationEntryCandidate *, int (__cdecl *)(int)) __asm__("FUN_00480aa5");
extern int __cdecl cxx_emit_saved_thunk_tree(int) __asm__("FUN_00480a68");
int __cdecl cxx_emit_this_adjustment_thunk(SdsNominalRecordCandidate *thunk_record) __asm__("FUN_0048074c");

int __cdecl cxx_emit_this_adjustment_thunk(SdsNominalRecordCandidate *thunk_record)
{
  SdsNodeCandidate *adjustment_constant;
  SdsNominalRecordCandidate *helper_formals;
  SdsNodeCandidate *helper_designator;
  SdsDerivationEntryCandidate *thunk_formals;
  unsigned int helper_argument_layout;
  SdsNodeCandidate *target_designator;
  SdsDerivationEntryCandidate *new_helper_derivation;
  /* The existing-helper path of the original leaves this slot unwritten. */
  int argument_bytes = 0;
  SdsDerivationEntryCandidate *helper_derivation;
  SdsDerivationEntryCandidate *target_symbol;
  SdsNodeCandidate *argument_tree;
  int argument_ordinal;
  SdsTypeHeaderCandidate result_type;
  int adjustment_helper;
  SdsNominalRecordCandidate *symbol_view;
  void *formal_cursor;

  symbol_view = thunk_record;
  lib_strcpy(&identifier_text, thunk_record->name_prefix_30);
  if ( cxx_symbol_scope_id(thunk_record) )
  {
    scope_stack_top -= 4;
    *(_WORD *)scope_stack_top = cxx_symbol_scope_id(symbol_view);
    *(_WORD *)(scope_stack_top + 2) = 0;
  }
  target_symbol = (SdsDerivationEntryCandidate *)find_symbol_of_type(0, (_DWORD *)&symbol_view->type_header_18);
  if ( !target_symbol )
    ccm_template_error(str_dovfthk);
  if ( cxx_symbol_scope_id(thunk_record) )
    scope_stack_top += 4;
  lib_strcpy(&identifier_text, str_this_adj);
  adjustment_helper = ccm_find_internal_symbol(0);
  if ( !adjustment_helper )
  {
    argument_bytes = 0;
    push_numbered_scope();
    ccm_create_internal_symbol((int *)&formal_cursor, nullptr, 114, 0);
    symbol_view = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol(&adjustment_helper, str_adjustment_helper_first_parameter, 96, 0);
    copy_words8((_DWORD *)&symbol_view->type_header_18, (const _DWORD *)sizeof_result_type);
    allocate_member_offset(&argument_bytes, sizeof_result_type, 3, nullptr);
    symbol_view = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol(&adjustment_helper, str_adjustment_helper_second_parameter, 96, 0);
    result_type.kind_qualifiers = 1;
    result_type.derivation_count = 2;
    result_type.derivation_table = cxx_default_function_derivation_table();
    result_type.derivation_index = -4;
    copy_words8((_DWORD *)&symbol_view->type_header_18, (const _DWORD *)&result_type);
    allocate_member_offset(&argument_bytes, &result_type, 3, nullptr);
    ccm_create_internal_symbol(&adjustment_helper, nullptr, 115, 0);
    advance_counter();
    *((_DWORD *)formal_cursor + 1) = (4 * argument_bytes) & 0x1FFFC | 3;
    allocate_derivation_table((int *)&helper_derivation, 1);
    new_helper_derivation = helper_derivation;
    helper_derivation->kind_or_flags = 2;
    new_helper_derivation->polymorphic_payload = (unsigned int)formal_cursor;
    result_type.derivation_count = 1;
    result_type.derivation_table = helper_derivation;
    result_type.derivation_index = 0;
    mark_parameters(&result_type);
    adjustment_helper = declare_implicit_with_storage(&result_type, 0, 1, 0);
  }
  formal_cursor = (void *)ccm_function_descriptor((SdsTypeHeaderCandidate *)(adjustment_helper + 24));
  result_type.kind_qualifiers = 1;
  result_type.derivation_count = 1;
  result_type.derivation_table = cxx_default_function_derivation_table();
  result_type.derivation_index = 0;
  target_designator = make_symbol_value(target_symbol, &result_type, 0);
  adjustment_constant = make_int_constant(*(_DWORD *)&thunk_record->flags_04);
  argument_tree = ccm1q_construct_49_50(50, adjustment_constant, target_designator);
  argument_ordinal = 1;
  argument_tree = convert_call_argument(argument_tree, &argument_bytes, &formal_cursor, &argument_ordinal);
  result_type.derivation_count = 0;
  helper_formals = (SdsNominalRecordCandidate *)ccm_function_descriptor((SdsTypeHeaderCandidate *)(adjustment_helper + 24));
  helper_argument_layout = parameter_bytes(helper_formals);
  helper_designator = make_symbol_value((SdsDerivationEntryCandidate *)adjustment_helper, (SdsTypeHeaderCandidate *)(adjustment_helper + 24), 0);
  cxx_saved_adjustment_expression = make_typed_node(48, argument_tree, helper_designator, helper_argument_layout, &result_type);
  thunk_formals = cxx_default_function_derivation_table();
  return cxx_compile_synthesized_function(1, 1, thunk_record, thunk_formals, cxx_emit_saved_thunk_tree);
}
