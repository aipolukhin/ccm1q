/* 0043b7fe cxx_queue_declared_object_destructor (READ: IDA. Builds destruction for a declared object and records it for parameter, module or guarded static cleanup.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *input_type) __asm__("FUN_0043a8b0");
extern SdsTypeDescriptorCandidate *__cdecl cxx_underlying_class_descriptor(_DWORD *original_type) __asm__("FUN_0042f862");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern BOOL __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *) __asm__("FUN_00485d3e");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_address_of(SdsNodeCandidate *) __asm__("FUN_0048b16c");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_0042fe77");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record) __asm__("FUN_0043ce36");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern int __cdecl cxx_build_vector_destructor(_DWORD *object_expression, SdsTypeHeaderCandidate *type_header, int destructor_flags) __asm__("FUN_0043c9cb");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_build_implicit_object_call(SdsNominalRecordCandidate *method_record, SdsNodeCandidate *object_expression, SdsNodeCandidate *argument_tree, _DWORD *result_flags_address) __asm__("FUN_00414c88");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
extern SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *object_expression, char destructor_flags, int call_existing_destructor, _DWORD *cleanup_flags) __asm__("FUN_0043c438");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_parameter_destructors __asm__("DAT_004bd6e4");
extern SdsNominalRecordCandidate *__cdecl set_reverse_compiler_list_entry(SdsNameListBlock *block, int index, int count, SdsNominalRecordCandidate *value) __asm__("FUN_00432184");
extern int local_frame_bytes __asm__("DAT_004bd6e0");
extern int cxx_parameter_destructor_count __asm__("DAT_004b81cc");
extern SdsNameListBlock *cxx_static_destructor_list __asm__("DAT_004bc464");
extern SdsNodeCandidate *__cdecl cxx_make_static_initializer_guard(SdsNominalRecordCandidate *) __asm__("FUN_0042c318");
extern SdsCompilerActionCandidate *__cdecl add_or_note_expression(int) __asm__("FUN_0042bf31");
extern SdsNameListBlock *initializer_pending_count __asm__("DAT_004bd624");
extern SdsNameListBlock *cxx_local_static_dtors __asm__("DAT_004bd6dc");
extern SdsNominalRecordCandidate *ccm1q_ref_004bdc34 __asm__("DAT_004bdc34");
int __cdecl cxx_queue_declared_object_destructor(SdsNominalRecordCandidate *symbol, int scope_kind) __asm__("FUN_0043b7fe");

int __cdecl cxx_queue_declared_object_destructor(SdsNominalRecordCandidate *symbol, int scope_kind)
{
  SdsNodeCandidate *variable_node;
  SdsNodeCandidate *symbol_node;
  SdsNodeCandidate *synthesized_object;
  SdsNodeCandidate *declared_object;
  SdsNodeCandidate *destructor_call;
  int recorded_call;
  SdsNodeCandidate *zero_constant;
  SdsNodeCandidate *lowered_destructor;
  SdsNodeCandidate *guard_assignment;
  SdsNodeCandidate *destructor_argument;
  SdsNodeCandidate *lowered_zero;
  _DWORD cleanup_flags;
  SdsNodeCandidate *node;
  int guard_created;
  SdsTypeHeaderCandidate type_header;
  SdsTypeHeaderCandidate *object_type;
  SdsNominalRecordCandidate *declaring_class;
  SdsNominalRecordCandidate *member_record;

  copy_words8((_DWORD *)&type_header, (const _DWORD *)&symbol->type_header_18);
  if ( !cxx_type_needs_destruction(&type_header) )
    return 0;
  if ( type_base_code_is_768(&type_header) )
    declaring_class = (SdsNominalRecordCandidate *)cxx_underlying_class_descriptor(&type_header);
  else
    declaring_class = (SdsNominalRecordCandidate *)struct_descriptor(&type_header);
  if ( symbol->record_class_14 == 96 )
  {
    variable_node = make_variable_node((int)symbol);
    object_type = (SdsTypeHeaderCandidate *)make_address_of(variable_node);
  }
  else
  {
    symbol_node = make_symbol_value((SdsDerivationEntryCandidate *)symbol, &type_header, 0);
    object_type = (SdsTypeHeaderCandidate *)make_address_of_function((int)symbol_node);
  }
  if ( ccm_qualifier_test(&type_header, 0xC0u, 3u) )
  {
    clear_qualifiers(&type_header, 192, 3);
    make_pointer_type(&type_header, object_type);
  }
  if ( type_base_code_is_768(&type_header) )
  {
    member_record = cxx_find_class_destructor(declaring_class);
    if ( member_record )
      cxx_check_member_access(member_record, 0, declaring_class, nullptr, 0, nullptr, 0);
    node = (SdsNodeCandidate *)cxx_build_vector_destructor(object_type, &type_header, 0);
  }
  else
  {
    cleanup_flags = 0;
    member_record = cxx_find_class_destructor(declaring_class);
    if ( member_record )
    {
      cxx_check_member_access(member_record, 0, declaring_class, nullptr, 0, nullptr, 0);
      destructor_argument = make_int_constant(2u);
      declared_object = cxx_copy_stable_object_expression(object_type);
      destructor_call = cxx_build_implicit_object_call(member_record, declared_object, destructor_argument, &cleanup_flags);
      recorded_call = check_const_assignments((int)destructor_call);
      node = effects_of(recorded_call);
    }
    else
    {
      synthesized_object = cxx_copy_stable_object_expression(object_type);
      node = cxx_synthesize_destructor(declaring_class, synthesized_object, 2, 0, &cleanup_flags);
    }
    if ( cleanup_flags )
    {
      zero_constant = make_int_constant(0);
      lowered_zero = backend_convert_expression_type(zero_constant, &ccm1q_ref_004b4b40);
      lowered_destructor = backend_convert_expression_type(node, &ccm1q_ref_004b4b40);
      node = make_conditional((SdsNodeCandidate *)object_type, lowered_destructor, lowered_zero);
    }
  }
  guard_created = 0;
  if ( node )
  {
    if ( symbol->record_class_14 == 96 )
    {
      symbol->flags_08 |= 2u;
      if ( cxx_parameter_destructor_count <= local_frame_bytes )
        append_symbol_to_block_list((SdsNominalRecordCandidate *)node, &cxx_parameter_destructors);
      else
        set_reverse_compiler_list_entry(
          cxx_parameter_destructors,
          local_frame_bytes,
          cxx_parameter_destructor_count,
          (SdsNominalRecordCandidate *)node);
      if ( cxx_parameter_destructor_count < ++local_frame_bytes )
        cxx_parameter_destructor_count = local_frame_bytes;
    }
    else if ( scope_kind == 1 )
    {
      append_symbol_to_block_list((SdsNominalRecordCandidate *)node, &cxx_static_destructor_list);
    }
    else
    {
      if ( !initializer_pending_count )
      {
        guard_created = 1;
        guard_assignment = cxx_make_static_initializer_guard(symbol);
        add_or_note_expression((int)guard_assignment);
      }
      append_symbol_to_block_list(symbol, &cxx_local_static_dtors);
      append_symbol_to_block_list(ccm1q_ref_004bdc34, &cxx_local_static_dtors);
    }
  }
  return guard_created;
}
