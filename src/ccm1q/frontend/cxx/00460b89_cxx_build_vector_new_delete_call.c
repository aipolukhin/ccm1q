/* 00460b89 cxx_build_vector_new_delete_call (READ: IDA. Declares or finds the vector_new or vector_delete helper and constructs its call arguments.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsTypeHeaderCandidate vector_delete_type __asm__("DAT_004b8768");
extern SdsTypeHeaderCandidate vector_new_type __asm__("DAT_004b8788");
extern __int16 push_numbered_scope() __asm__("FUN_0047b2a5");
extern SdsFunctionDescriptorCandidate *__cdecl cxx_begin_function_descriptor(int use_scope_mode) __asm__("FUN_004612a9");
extern int __cdecl cxx_append_parameter_type(SdsTypeHeaderCandidate *parameter_type, char *name, int argument_bytes) __asm__("FUN_00461352");
extern SdsTypeHeaderCandidate ccm1q_ref_004a8518 __asm__("DAT_004a8518");
extern char ccm1q_ref_004a8684[4] __asm__("DAT_004a8684");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern char ccm1q_ref_004a8688[4] __asm__("DAT_004a8688");
extern char ccm1q_ref_004a868c[4] __asm__("DAT_004a868c");
extern SdsTypeHeaderCandidate int_type_header __asm__("DAT_004b4b68");
extern char ccm1q_ref_004a8690[4] __asm__("DAT_004a8690");
extern SdsDerivationEntryCandidate *__cdecl cxx_make_vector_new_delete_formals(int is_destruction) __asm__("FUN_004613a8");
extern char ccm1q_ref_004a8694[4] __asm__("DAT_004a8694");
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptorCandidate *descriptor, int argument_bytes) __asm__("FUN_00461316");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern unsigned int __cdecl mark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043581d");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_vector_delete[] __asm__("s__vector_delete_004a8698");
extern char str_vector_new[] __asm__("s__vector_new_004a86a8");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class) __asm__("FUN_00434d80");
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern SdsNominalRecordCandidate *__cdecl cxx_find_or_declare_qualified_method(SdsNominalRecordCandidate *member_record, SdsClassLookupState *scope) __asm__("FUN_00414cfe");
extern __int16 __cdecl queue_cxx_static_initializer(SdsNominalRecordCandidate *symbol) __asm__("FUN_0044cd96");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern SdsNominalRecordCandidate *diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
SdsNodeCandidate *__cdecl cxx_build_vector_new_delete_call(int is_destruction, SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate *symbol, SdsNodeCandidate *node, SdsNodeCandidate *object_argument, unsigned int helper_flags) __asm__("FUN_00460b89");

SdsNodeCandidate *__cdecl cxx_build_vector_new_delete_call(
        int is_destruction,
        SdsNominalRecordCandidate *class_record,
        SdsNominalRecordCandidate *symbol,
        SdsNodeCandidate *node,
        SdsNodeCandidate *object_argument,
        unsigned int helper_flags)
{
  int bytes_with_object;
  int bytes_with_element_size;
  int bytes_with_extent;
  SdsNodeCandidate *size_argument;
  SdsNodeCandidate *object_and_size;
  SdsNodeCandidate *flags_argument;
  SdsNodeCandidate *method_value;
  SdsNodeCandidate *callback_argument;
  SdsNodeCandidate *helper_callee;
  int argument_bytes;
  int argument_bytesa;
  SdsTypeHeaderCandidate *helper_type;
  SdsFunctionDescriptorCandidate *descriptor;
  SdsNodeCandidate *argument_tree;
  SdsNodeCandidate *argument_treea;
  SdsNodeCandidate *argument_treeb;
  SdsNodeCandidate *argument_treec;
  SdsClassLookupState lookup_state;
  SdsTypeHeaderCandidate parameter_type;
  SdsNominalRecordCandidate *helper_symbol;

  if ( is_destruction )
    helper_type = &vector_delete_type;
  else
    helper_type = &vector_new_type;
  if ( !helper_type->kind_qualifiers )
  {
    push_numbered_scope();
    descriptor = cxx_begin_function_descriptor(0);
    bytes_with_object = cxx_append_parameter_type(&ccm1q_ref_004a8518, ccm1q_ref_004a8684, 0);
    bytes_with_element_size = cxx_append_parameter_type(sizeof_result_type, ccm1q_ref_004a8688, bytes_with_object);
    bytes_with_extent = cxx_append_parameter_type(sizeof_result_type, ccm1q_ref_004a868c, bytes_with_element_size);
    argument_bytes = cxx_append_parameter_type(&int_type_header, ccm1q_ref_004a8690, bytes_with_extent);
    parameter_type.kind_qualifiers = 1;
    parameter_type.derivation_count = 2;
    parameter_type.derivation_index = -4;
    parameter_type.derivation_table = cxx_make_vector_new_delete_formals(is_destruction);
    argument_bytesa = cxx_append_parameter_type(&parameter_type, ccm1q_ref_004a8694, argument_bytes);
    cxx_end_function_descriptor(descriptor, argument_bytesa);
    advance_counter();
    parameter_type.kind_qualifiers = 1;
    parameter_type.derivation_index = 0;
    if ( is_destruction )
    {
      parameter_type.derivation_count = 1;
      allocate_derivation_table((int *)&parameter_type.derivation_table, 1);
    }
    else
    {
      parameter_type.derivation_count = 2;
      allocate_derivation_table((int *)&parameter_type.derivation_table, 2);
      set_derivation((int)&parameter_type, 1, 4, 0);
    }
    set_derivation_at((int)&parameter_type, 0, 2, (int)descriptor);
    copy_words8(helper_type, &parameter_type);
    mark_parameters(helper_type);
  }
  lib_strcpy(&identifier_text, is_destruction ? str_vector_delete : str_vector_new);
  helper_symbol = find_symbol_of_type(0, helper_type);
  if ( !helper_symbol )
    helper_symbol = (SdsNominalRecordCandidate *)declare_implicit_with_storage(helper_type, 0, 1, 2);
  if ( symbol->record_class_14 == 98 )
  {
    lookup_state.depth = 0;
    cxx_push_class_scope(&lookup_state, class_record);
    symbol = cxx_find_or_declare_qualified_method(symbol, &lookup_state);
    queue_cxx_static_initializer(symbol);
  }
  argument_tree = backend_convert_expression_type(node, &ccm1q_ref_004a8518);
  size_argument = make_typed_constant(*(_DWORD *)&class_record->flags_04, sizeof_result_type);
  object_and_size = ccm1q_construct_49_50(50, argument_tree, size_argument);
  argument_treea = ccm1q_construct_49_50(50, object_and_size, object_argument);
  flags_argument = make_int_constant(helper_flags);
  argument_treeb = ccm1q_construct_49_50(50, argument_treea, flags_argument);
  parameter_type.kind_qualifiers = 1;
  parameter_type.derivation_count = 1;
  parameter_type.derivation_table = cxx_make_vector_new_delete_formals(is_destruction);
  parameter_type.derivation_index = 0;
  method_value = make_symbol_value((SdsDerivationEntryCandidate *)symbol, &parameter_type, 0);
  callback_argument = decay_operand(method_value);
  argument_treec = ccm1q_construct_49_50(50, argument_treeb, callback_argument);
  copy_words8(&parameter_type, &helper_symbol->type_header_18.kind_qualifiers);
  diagnostic_function_symbol = helper_symbol;
  helper_callee = make_symbol_value((SdsDerivationEntryCandidate *)helper_symbol, &parameter_type, 0);
  return bcall(argument_treec, helper_callee);
}
