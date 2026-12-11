/* 00460eb3 cxx_build_vector_apply_call (READ: IDA. Declares or finds vector_apply and pairs the element pointers, count and copy function for the call.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern __int16 push_numbered_scope() __asm__("FUN_0047b2a5");
extern SdsFunctionDescriptorCandidate *__cdecl cxx_begin_function_descriptor(int use_scope_mode) __asm__("FUN_004612a9");
extern int __cdecl cxx_append_parameter_type(SdsTypeHeaderCandidate *parameter_type, char *name, int argument_bytes) __asm__("FUN_00461352");
extern SdsTypeHeaderCandidate ccm1q_ref_004a8518 __asm__("DAT_004a8518");
extern char ccm1q_ref_004a86b4[4] __asm__("DAT_004a86b4");
extern char ccm1q_ref_004a86b8[4] __asm__("DAT_004a86b8");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern char ccm1q_ref_004a86bc[4] __asm__("DAT_004a86bc");
extern char ccm1q_ref_004a86c0[4] __asm__("DAT_004a86c0");
extern SdsDerivationEntryCandidate *__cdecl cxx_make_vector_apply_formals(void) __asm__("FUN_0046143b");
extern char ccm1q_ref_004a86c4[4] __asm__("DAT_004a86c4");
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptorCandidate *descriptor, int argument_bytes) __asm__("FUN_00461316");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate vector_apply_type __asm__("DAT_004b8770");
extern unsigned int __cdecl mark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043581d");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_vector_apply[] __asm__("s__vector_apply_004a86c8");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class) __asm__("FUN_00434d80");
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern SdsNominalRecordCandidate *__cdecl cxx_find_or_declare_qualified_method(SdsNominalRecordCandidate *member_record, SdsClassLookupState *scope) __asm__("FUN_00414cfe");
extern __int16 __cdecl queue_cxx_static_initializer(SdsNominalRecordCandidate *symbol) __asm__("FUN_0044cd96");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern SdsNominalRecordCandidate *diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
SdsNodeCandidate *__cdecl cxx_build_vector_apply_call(SdsNodeCandidate *node, SdsNodeCandidate *counterpart, signed int element_size, int array_bytes, SdsNominalRecordCandidate *symbol, SdsNominalRecordCandidate *class_record) __asm__("FUN_00460eb3");

SdsNodeCandidate *__cdecl cxx_build_vector_apply_call(
        SdsNodeCandidate *node,
        SdsNodeCandidate *counterpart,
        signed int element_size,
        int array_bytes,
        SdsNominalRecordCandidate *symbol,
        SdsNominalRecordCandidate *class_record)
{
  int bytes_with_destination;
  int bytes_with_source;
  int bytes_with_element_size;
  SdsNodeCandidate *source_argument;
  SdsNodeCandidate *size_argument;
  SdsNodeCandidate *element_count;
  SdsNodeCandidate *method_value;
  SdsNodeCandidate *callback_argument;
  SdsNodeCandidate *helper_callee;
  int argument_bytes;
  int argument_bytesa;
  SdsFunctionDescriptorCandidate *descriptor;
  SdsNodeCandidate *argument_tree;
  SdsNodeCandidate *argument_treea;
  SdsNodeCandidate *argument_treeb;
  SdsNodeCandidate *argument_treec;
  SdsNodeCandidate *argument_treed;
  SdsClassLookupState lookup_state;
  SdsTypeHeaderCandidate target_type;
  SdsTypeHeaderCandidate parameter_type;
  SdsNominalRecordCandidate *helper_symbol;

  if ( !vector_apply_type.kind_qualifiers )
  {
    push_numbered_scope();
    descriptor = cxx_begin_function_descriptor(0);
    bytes_with_destination = cxx_append_parameter_type(&ccm1q_ref_004a8518, ccm1q_ref_004a86b4, 0);
    bytes_with_source = cxx_append_parameter_type(&ccm1q_ref_004a8518, ccm1q_ref_004a86b8, bytes_with_destination);
    bytes_with_element_size = cxx_append_parameter_type(sizeof_result_type, ccm1q_ref_004a86bc, bytes_with_source);
    argument_bytes = cxx_append_parameter_type(sizeof_result_type, ccm1q_ref_004a86c0, bytes_with_element_size);
    parameter_type.kind_qualifiers = 1;
    parameter_type.derivation_count = 2;
    parameter_type.derivation_index = -4;
    parameter_type.derivation_table = cxx_make_vector_apply_formals();
    argument_bytesa = cxx_append_parameter_type(&parameter_type, ccm1q_ref_004a86c4, argument_bytes);
    cxx_end_function_descriptor(descriptor, argument_bytesa);
    advance_counter();
    parameter_type.kind_qualifiers = 1;
    parameter_type.derivation_count = 1;
    parameter_type.derivation_index = 0;
    allocate_derivation_table((int *)&parameter_type.derivation_table, 1);
    set_derivation_at((int)&parameter_type, 0, 2, (int)descriptor);
    copy_words8(&vector_apply_type, &parameter_type);
    mark_parameters(&vector_apply_type);
  }
  lib_strcpy(&identifier_text, str_vector_apply);
  helper_symbol = find_symbol_of_type(0, &vector_apply_type);
  if ( !helper_symbol )
    helper_symbol = (SdsNominalRecordCandidate *)declare_implicit_with_storage(&vector_apply_type, 0, 1, 2);
  if ( symbol->record_class_14 == 98 )
  {
    lookup_state.depth = 0;
    cxx_push_class_scope(&lookup_state, class_record);
    symbol = cxx_find_or_declare_qualified_method(symbol, &lookup_state);
    queue_cxx_static_initializer(symbol);
  }
  target_type.kind_qualifiers = 1;
  target_type.derivation_count = 1;
  target_type.derivation_index = -4;
  argument_tree = backend_convert_expression_type(node, &target_type);
  source_argument = backend_convert_expression_type(counterpart, &target_type);
  argument_treea = ccm1q_construct_49_50(50, argument_tree, source_argument);
  size_argument = make_typed_constant(element_size, sizeof_result_type);
  argument_treeb = ccm1q_construct_49_50(50, argument_treea, size_argument);
  parameter_type.kind_qualifiers = 37;
  parameter_type.derivation_count = 0;
  element_count = make_typed_constant(array_bytes / element_size, &parameter_type);
  argument_treec = ccm1q_construct_49_50(50, argument_treeb, element_count);
  parameter_type.kind_qualifiers = 1;
  parameter_type.derivation_count = 1;
  parameter_type.derivation_table = cxx_make_vector_apply_formals();
  parameter_type.derivation_index = 0;
  method_value = make_symbol_value((SdsDerivationEntryCandidate *)symbol, &parameter_type, 0);
  callback_argument = decay_operand(method_value);
  argument_treed = ccm1q_construct_49_50(50, argument_treec, callback_argument);
  copy_words8(&parameter_type, &helper_symbol->type_header_18.kind_qualifiers);
  diagnostic_function_symbol = helper_symbol;
  helper_callee = make_symbol_value((SdsDerivationEntryCandidate *)helper_symbol, &parameter_type, 0);
  return bcall(argument_treed, helper_callee);
}
