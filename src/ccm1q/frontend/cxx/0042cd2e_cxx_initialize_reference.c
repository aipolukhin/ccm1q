/* 0042cd2e cxx_initialize_reference (READ: IDA. Binds a reference to a compatible object or materializes a temporary with the required initialization and cleanup.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *initializer_aggregate __asm__("DAT_004bdc38");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486a80");
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *) __asm__("FUN_0042f58d");
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern char opt_2f __asm__("DAT_004be66f");
extern char *__cdecl diagnostic_context_text(int) __asm__("FUN_0040bc27");
extern char __cdecl report_error_with_text(char *, int) __asm__("FUN_0048e270");
extern char str_incompatible_type_for_referenc[] __asm__("s_%sincompatible_type_for_referenc_004a56e0");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *, unsigned int, unsigned int) __asm__("FUN_00485dc3");
extern int __cdecl reads_volatile(SdsTypeHeaderCandidate *) __asm__("FUN_00485fd4");
extern void __cdecl cxx_normalize_member_or_constant_operand(SdsNodeCandidate **) __asm__("FUN_0042e626");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *) __asm__("FUN_0042f5bd");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *) __asm__("FUN_0042bf78");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *, char, int) __asm__("FUN_0042fe77");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern char ccm1q_ref_004a57d8[4] __asm__("DAT_004a57d8");
extern int ccm_new_internal_name_id(void) __asm__("FUN_004058a7");
extern int __cdecl make_symbol_value(int, int, int) __asm__("FUN_0043e365");
extern int __cdecl make_temporary(SdsTypeHeaderCandidate *) __asm__("FUN_00455624");
extern SdsNominalRecordCandidate *__cdecl cxx_make_object_temporary(SdsTypeHeaderCandidate *) __asm__("FUN_0043be14");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *) __asm__("FUN_0042f647");
extern int __cdecl cxx_queue_declared_object_destructor(SdsNominalRecordCandidate *, int) __asm__("FUN_0043b7fe");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *) __asm__("FUN_0043a8b0");
extern SdsNominalRecordCandidate *initializer_symbol __asm__("DAT_004bd630");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl cxx_copy_construct(SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_00426e99");
extern SdsNodeCandidate *__cdecl make_assignment(int, _BYTE *, SdsNodeCandidate *) __asm__("FUN_0040f033");
extern int __cdecl cxx_is_class_temporary(const SdsNodeCandidate *) __asm__("FUN_0043aa66");
extern int __cdecl cxx_passes_class_copy(const SdsTypeHeaderCandidate *) __asm__("FUN_0041dbe8");
extern int initializer_has_code __asm__("DAT_004bd634");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *, SdsNameListBlock **) __asm__("FUN_00431f0b");
extern SdsNameListBlock *initializer_pending_count __asm__("DAT_004bd624");
extern SdsNameListBlock *cxx_static_constructor_list __asm__("DAT_004bc468");
extern int initializer_not_file_scope __asm__("DAT_004bd628");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern int __cdecl ccm1q_construct_49_50(int, _BYTE *, _BYTE *) __asm__("FUN_0040d010");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *) __asm__("FUN_00485c39");
extern BOOL __cdecl type_base_code_is_768(_BYTE *) __asm__("FUN_00485d3e");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
extern int __cdecl cxx_conditional_binds_reference(const SdsNodeCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0042be30");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *) __asm__("FUN_0048593d");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_004156a5");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *) __asm__("FUN_0042f697");
SdsNodeCandidate *__cdecl cxx_initialize_reference(SdsTypeHeaderCandidate *reference_type, SdsNodeCandidate *initializer, int argument_index) __asm__("FUN_0042cd2e");

SdsNodeCandidate *__cdecl cxx_initialize_reference(SdsTypeHeaderCandidate *reference_type, SdsNodeCandidate *initializer, int argument_index)
{
  const int declaration_initializer = argument_index == -1;
  initializer_aggregate = nullptr;
  if ( declaration_initializer )
    argument_index = 0;

  SdsTypeHeaderCandidate referent_type;
  SdsTypeHeaderCandidate value_type;
  ccm_header_base_step(reference_type, &referent_type);
  copy_words8((unsigned int *)&value_type, (const unsigned int *)&initializer->type_header);
  if ( derivation_has_kind8(&value_type) && types_assignable((_DWORD *)reference_type, (_DWORD *)&value_type, 1) )
    return initializer;

  int binds_to_base = 0;
  if ( (cxx_find_indirection_operand(initializer) || cxx_conditional_binds_reference(initializer, &referent_type))
    && (types_assignable((_DWORD *)&referent_type, (_DWORD *)&value_type, 32)
     || (type_base_code(&referent_type) == 10 && type_base_code(&value_type) == 10
       && (binds_to_base = pointer_targets_compatible(&value_type, &referent_type)) != 0))
    && (!declaration_initializer || binds_to_base
     || (!cxx_is_constructed_aggregate(&referent_type) && !cxx_type_needs_destruction(&referent_type))
     || !cxx_is_class_temporary(initializer)) )
  {
    if ( !types_assignable((_DWORD *)&referent_type, (_DWORD *)&value_type, 1) )
    {
      const char previous_diagnostic_option = opt_2f;
      opt_2f = 1;
      if ( (!ccm_qualifier_test(&referent_type, 0x40, 1) && ccm_qualifier_test(&value_type, 0x40, 1))
        || (!ccm_qualifier_test(&referent_type, 0x80, 2)
         && (reads_volatile(&initializer->type_header) || ccm_qualifier_test(&value_type, 0x80, 2))) )
        report_error_with_text(str_incompatible_type_for_referenc, (int)diagnostic_context_text(argument_index));
      opt_2f = previous_diagnostic_option;
    }
    if ( initializer->opcode == 19 && derivation_has_kind16((SdsTypeHeaderCandidate *)initializer->value_or_left_1c) )
      cxx_normalize_member_or_constant_operand(&initializer);
    initializer = cxx_member_address(initializer);
    if ( binds_to_base )
    {
      make_pointer_type(&referent_type, &value_type);
      return backend_convert_expression_type(initializer, &value_type);
    }
    return initializer;
  }
  if ( !ccm_qualifier_test(&referent_type, 0x40, 1) || header_is_function(&referent_type) || type_base_code_is_768((_BYTE *)&referent_type) )
  {
    report_error_with_text(str_incompatible_type_for_referenc, (int)diagnostic_context_text(argument_index));
    return make_int_constant(0);
  }

  SdsTypeHeaderCandidate temporary_type;
  SdsNodeCandidate *temporary;
  copy_words8((unsigned int *)&temporary_type, (const unsigned int *)&referent_type);
  clear_qualifiers(&temporary_type, 64, 1);
  if ( declaration_initializer && initializer_symbol->record_class_14 != '`' )
  {
    SdsNominalRecordCandidate *temporary_symbol;
    ccm_create_internal_symbol((_DWORD *)&temporary_symbol, ccm1q_ref_004a57d8, 8, 0);
    temporary_symbol->flags_08 |= 9;
    copy_words8((unsigned int *)&temporary_symbol->type_header_18, (const unsigned int *)&temporary_type);
    *nominal_record_label_slot(temporary_symbol) = ccm_new_internal_name_id();
    initializer_aggregate = temporary_symbol;
    temporary = (SdsNodeCandidate *)make_symbol_value((int)temporary_symbol, (int)&temporary_type, 0);
  }
  else
  {
    if ( declaration_initializer || !is_struct_or_union_type(&temporary_type) )
      temporary = (SdsNodeCandidate *)make_temporary(&temporary_type);
    else
    {
      SdsNominalRecordCandidate *temporary_symbol = cxx_make_object_temporary(&temporary_type);
      temporary = make_indirection(make_variable_node((int)temporary_symbol));
    }
    if ( declaration_initializer && cxx_type_needs_destruction(&temporary_type) )
    {
      SdsNodeCandidate *symbol_expression = (SdsNodeCandidate *)temporary->value_or_left_1c;
      cxx_queue_declared_object_destructor((SdsNominalRecordCandidate *)symbol_expression->value_or_left_1c, 4);
    }
  }

  initializer = backend_convert_expression_type(initializer, &temporary_type);
  if ( cxx_is_class_temporary(initializer) || cxx_passes_class_copy(&temporary_type) )
    initializer = cxx_copy_construct(make_address_of_function((int)temporary), initializer);
  else
  {
    SdsNodeCandidate *converted = backend_convert_expression_type(initializer, &temporary_type);
    initializer = make_assignment(51, (_BYTE *)temporary, converted);
  }
  if ( !initializer_aggregate )
  {
    _WORD *copy = copy_expression_tree((_DWORD *)temporary);
    SdsNodeCandidate *address = make_address_of_function((int)copy);
    return (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)initializer, (_BYTE *)address);
  }
  if ( initializer_not_file_scope )
  {
    initializer_has_code = 1;
    append_symbol_to_block_list((SdsNominalRecordCandidate *)initializer, &initializer_pending_count);
  }
  else
    append_symbol_to_block_list((SdsNominalRecordCandidate *)initializer, &cxx_static_constructor_list);
  if ( cxx_type_needs_destruction(&temporary_type) )
    cxx_queue_declared_object_destructor(initializer_aggregate, initializer_not_file_scope == 0 ? 1 : 4);
  return make_address_of_function((int)backend_copy_expression_node(temporary));
}
