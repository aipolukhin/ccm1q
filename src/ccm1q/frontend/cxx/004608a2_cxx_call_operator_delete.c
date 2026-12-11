/* 004608a2 cxx_call_operator_delete (READ: IDA. Builds the class or global operator delete call for an object pointer.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_operator_delete_004a8530[] __asm__("s_operator_delete_004a8530");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl cxx_resolve_member_call(SdsNominalRecordCandidate **, SdsTypeHeaderCandidate *, SdsNodeCandidate *, SdsNodeCandidate *, SdsNominalRecordCandidate *, unsigned int) __asm__("FUN_00415752");
extern SdsNominalRecordCandidate *diagnostic_function_symbol __asm__("DAT_004be874");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern SdsNodeCandidate *__cdecl bcall(SdsNodeCandidate *argument_tree, SdsNodeCandidate *callee_node) __asm__("FUN_0040ff38");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern __int16 push_numbered_scope() __asm__("FUN_0047b2a5");
extern SdsFunctionDescriptorCandidate *__cdecl cxx_begin_function_descriptor(int use_scope_mode) __asm__("FUN_004612a9");
extern int __cdecl cxx_append_parameter_type(SdsTypeHeaderCandidate *parameter_type, char *name, int argument_bytes) __asm__("FUN_00461352");
extern SdsTypeHeaderCandidate ccm1q_ref_004a8518 __asm__("DAT_004a8518");
extern char ccm1q_ref_004a8680[4] __asm__("DAT_004a8680");
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptorCandidate *descriptor, int argument_bytes) __asm__("FUN_00461316");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern SdsTypeHeaderCandidate ccm1q_ref_004b8778 __asm__("DAT_004b8778");
extern unsigned int __cdecl mark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043581d");
extern int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class) __asm__("FUN_00434d80");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
SdsNodeCandidate *__cdecl cxx_call_operator_delete(SdsNodeCandidate *node, SdsNominalRecordCandidate *descriptor) __asm__("FUN_004608a2");

SdsNodeCandidate *__cdecl cxx_call_operator_delete(SdsNodeCandidate *node, SdsNominalRecordCandidate *descriptor)
{
  int member_in_class;
  SdsNodeCandidate *zero_constant;
  SdsNodeCandidate *class_delete_call;
  SdsNodeCandidate *global_pointer_argument;
  SdsNodeCandidate *null_result;
  SdsNodeCandidate *global_delete_callee;
  SdsNodeCandidate *argument_tree;
  SdsNodeCandidate *argument_treea;
  SdsNodeCandidate *size_argument;
  int argument_bytes;
  SdsTypeHeaderCandidate *path_out;
  int access_out;
  int marked_count;
  SdsTypeHeaderCandidate operator_type;
  SdsNodeCandidate *callee_node;
  SdsNominalRecordCandidate *member_out;
  SdsFunctionDescriptorCandidate *global_delete_formals;

  lib_strcpy(&identifier_text, str_operator_delete_004a8530);
  if ( descriptor
    && (member_in_class = cxx_find_member_in_class(descriptor, &member_out, &path_out, &access_out, 0),
        marked_count = member_in_class,
        member_in_class >= 0) )
  {
    if ( member_in_class > 0 )
      cxx_report_ambiguous_lookup((int)descriptor, (int)path_out, 0);
    cxx_check_member_access(member_out, 0, descriptor, path_out, access_out, nullptr, 0);
    copy_words8(&operator_type, &member_out->type_header_18.kind_qualifiers);
    if ( cxx_count_function_parameters(&marked_count, &member_out->type_header_18, 0) == 2 )
      size_argument = make_typed_constant(*(_DWORD *)&descriptor->flags_04, sizeof_result_type);
    else
      size_argument = nullptr;
    callee_node = make_symbol_value((SdsDerivationEntryCandidate *)member_out, &operator_type, 0);
    if ( path_out )
      descriptor = (SdsNominalRecordCandidate *)ccm_function_descriptor(path_out + 3);
    name_lookup_cache.depth = 0;
    cxx_push_class_scope(&name_lookup_cache, descriptor);
    argument_tree = copy_expression_tree(node);
    if ( size_argument )
      argument_tree = ccm1q_construct_49_50(50, argument_tree, size_argument);
    argument_treea = (SdsNodeCandidate *)cxx_resolve_member_call(&member_out, &callee_node->type_header, argument_tree, 0, 0, 0);
    diagnostic_function_symbol = member_out;
    zero_constant = make_int_constant(0);
    null_result = backend_convert_expression_type(zero_constant, &ccm1q_ref_004b4b40);
    class_delete_call = bcall(argument_treea, callee_node);
    return make_conditional(node, class_delete_call, null_result);
  }
  else
  {
    member_out = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0);
    if ( !member_out )
    {
      if ( !ccm1q_ref_004b8778.kind_qualifiers )
      {
        push_numbered_scope();
        global_delete_formals = cxx_begin_function_descriptor(0);
        argument_bytes = cxx_append_parameter_type(&ccm1q_ref_004a8518, ccm1q_ref_004a8680, 0);
        cxx_end_function_descriptor(global_delete_formals, argument_bytes);
        advance_counter();
        operator_type.kind_qualifiers = 1;
        operator_type.derivation_count = 1;
        operator_type.derivation_index = 0;
        allocate_derivation_table((int *)&operator_type.derivation_table, 1);
        set_derivation_at((int)&operator_type, 0, 2, (int)global_delete_formals);
        copy_words8(&ccm1q_ref_004b8778, &operator_type);
        mark_parameters(&ccm1q_ref_004b8778);
      }
      member_out = (SdsNominalRecordCandidate *)declare_implicit_with_storage(&ccm1q_ref_004b8778, 0, 1, 2);
    }
    copy_words8(&operator_type, &member_out->type_header_18.kind_qualifiers);
    diagnostic_function_symbol = member_out;
    global_delete_callee = make_symbol_value((SdsDerivationEntryCandidate *)member_out, &operator_type, 0);
    global_pointer_argument = backend_convert_expression_type(node, &ccm1q_ref_004a8518);
    return bcall(global_pointer_argument, global_delete_callee);
  }
}
