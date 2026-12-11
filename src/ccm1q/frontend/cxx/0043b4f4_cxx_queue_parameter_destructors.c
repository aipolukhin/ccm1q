/* 0043b4f4 cxx_queue_parameter_destructors (READ: IDA. Builds destruction expressions for by-value class parameters, reverses their order and saves the number of queued expressions.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_parameter_destructors __asm__("DAT_004bd6e4");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeHeaderCandidate function_type __asm__("DAT_004bd6b0");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_address_of(SdsNodeCandidate *) __asm__("FUN_0048b16c");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char, int) __asm__("FUN_0042fe77");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record) __asm__("FUN_0043ce36");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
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
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *input_type) __asm__("FUN_0043a8b0");
extern int cxx_parameter_destructor_count __asm__("DAT_004b81cc");
extern int local_frame_bytes __asm__("DAT_004bd6e0");
int __cdecl cxx_queue_parameter_destructors(void) __asm__("FUN_0043b4f4");

int __cdecl cxx_queue_parameter_destructors(void)
{
  SdsNodeCandidate *parameter_reference;
  SdsNodeCandidate *declared_object;
  SdsNodeCandidate *destructor_call;
  int normalized_call;
  SdsNodeCandidate *synthesized_object;
  SdsNodeCandidate *zero_constant;
  SdsNodeCandidate *lowered_destructor;
  SdsNodeCandidate *destructor_argument;
  SdsNodeCandidate *lowered_zero;
  SdsNameListBlock *block;
  int index;
  _DWORD cleanup_result;
  int destructor_count;
  SdsNameListBlock *destruction_blocks;
  SdsNodeCandidate *destruction_expression;
  SdsTypeHeaderCandidate *parameter_object_type;
  SdsTypeHeaderCandidate parameter_type;
  SdsNominalRecordCandidate *parameter;
  SdsNominalRecordCandidate *declaring_class;
  SdsNominalRecordCandidate *member_record;
  SdsNominalRecordCandidate *cursor;

  cxx_parameter_destructors = nullptr;
  destruction_blocks = nullptr;
  destructor_count = 0;
  cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(&function_type);
  while ( 1 )
  {
    parameter = *next_parameter_record(&cursor, &cursor);
    if ( parameter->record_class_14 == 's' )
      break;
    if ( cxx_type_needs_destruction(&parameter->type_header_18) )
    {
      cleanup_result = 0;
      declaring_class = (SdsNominalRecordCandidate *)struct_descriptor(&cursor->type_header_18);
      parameter_reference = make_variable_node((int)cursor);
      parameter_object_type = (SdsTypeHeaderCandidate *)make_address_of(parameter_reference);
      if ( ccm_qualifier_test(&cursor->type_header_18, 0xC0u, 3u) )
      {
        copy_words8((_DWORD *)&parameter_type, (const _DWORD *)&cursor->type_header_18);
        clear_qualifiers(&parameter_type, 192, 3);
        make_pointer_type(&parameter_type, parameter_object_type);
      }
      member_record = cxx_find_class_destructor(declaring_class);
      if ( member_record )
      {
        cxx_check_member_access(member_record, 0, declaring_class, nullptr, 0, nullptr, 0);
        destructor_argument = make_int_constant(2u);
        declared_object = cxx_copy_stable_object_expression(parameter_object_type);
        destructor_call = cxx_build_implicit_object_call(member_record, declared_object, destructor_argument, &cleanup_result);
        normalized_call = check_const_assignments((int)destructor_call);
        destruction_expression = effects_of(normalized_call);
      }
      else
      {
        synthesized_object = cxx_copy_stable_object_expression(parameter_object_type);
        destruction_expression = cxx_synthesize_destructor(declaring_class, synthesized_object, 2, 0, &cleanup_result);
      }
      if ( cleanup_result )
      {
        zero_constant = make_int_constant(0);
        lowered_zero = backend_convert_expression_type(zero_constant, &ccm1q_ref_004b4b40);
        lowered_destructor = backend_convert_expression_type(destruction_expression, &ccm1q_ref_004b4b40);
        destruction_expression = make_conditional((SdsNodeCandidate *)parameter_object_type, lowered_destructor, lowered_zero);
      }
      if ( destruction_expression )
      {
        ++destructor_count;
        append_symbol_to_block_list((SdsNominalRecordCandidate *)destruction_expression, &destruction_blocks);
      }
    }
  }
  if ( destructor_count )
  {
    for ( block = destruction_blocks; block; block = block->next )
    {
      for ( index = block->count - 1; index >= 0; --index )
      {
        destruction_expression = (SdsNodeCandidate *)block->records[index];
        append_symbol_to_block_list((SdsNominalRecordCandidate *)destruction_expression, &cxx_parameter_destructors);
      }
    }
  }
  cxx_parameter_destructor_count = destructor_count;
  local_frame_bytes = destructor_count;
  return destructor_count;
}
