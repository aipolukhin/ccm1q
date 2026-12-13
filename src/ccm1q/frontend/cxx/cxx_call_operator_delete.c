/* Builds the class or global operator delete call for an object pointer. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern char str_operator_delete_2[];
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsTypeHeader *sizeof_result_type;
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsClassLookupState name_lookup_cache;
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl cxx_resolve_member_call(SdsSymbol **, SdsTypeHeader *, SdsExpression *, SdsExpression *, SdsSymbol *, unsigned int);
extern SdsSymbol *diagnostic_function_symbol;
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsTypeHeader void_type_header;
extern SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
extern int __cdecl ccm_find_internal_symbol(char);
extern short push_numbered_scope();
extern SdsFunctionDescriptor *__cdecl cxx_begin_function_descriptor(int use_scope_mode);
extern int __cdecl cxx_append_parameter_type(SdsTypeHeader *parameter_type, char *name, int argument_bytes);
extern SdsTypeHeader cxx_void_pointer_type;
extern char operator_delete_pointer_argument_name[4];
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptor *descriptor, int argument_bytes);
extern void advance_counter();
extern int *__cdecl allocate_derivation_table(int *, short);
extern int __cdecl set_derivation_at(int, int, int, int);
extern SdsTypeHeader operator_delete_function_type;
extern unsigned int __cdecl mark_parameters(SdsTypeHeader *type_header);
extern int __cdecl declare_implicit_with_storage(SdsTypeHeader *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
SdsExpression *__cdecl cxx_call_operator_delete(SdsExpression *node, SdsSymbol *descriptor);

SdsExpression *__cdecl cxx_call_operator_delete(SdsExpression *node, SdsSymbol *descriptor)
{
  int member_in_class;
  SdsExpression *zero_constant;
  SdsExpression *class_delete_call;
  SdsExpression *global_pointer_argument;
  SdsExpression *null_result;
  SdsExpression *global_delete_callee;
  SdsExpression *argument_tree;
  SdsExpression *argument_treea;
  SdsExpression *size_argument;
  int argument_bytes;
  SdsTypeHeader *path_out;
  int access_out;
  int marked_count;
  SdsTypeHeader operator_type;
  SdsExpression *callee_node;
  SdsSymbol *member_out;
  SdsFunctionDescriptor *global_delete_formals;

  lib_strcpy(&identifier_text, str_operator_delete_2);
  if ( descriptor
    && (member_in_class = cxx_find_member_in_class(descriptor, &member_out, &path_out, &access_out, 0),
        marked_count = member_in_class,
        member_in_class >= 0) )
  {
    if ( member_in_class > 0 )
      cxx_report_ambiguous_lookup((int)descriptor, (int)path_out, 0);
    cxx_check_member_access(member_out, 0, descriptor, path_out, access_out, 0, 0);
    copy_words8(&operator_type, &member_out->type_header.kind_qualifiers);
    if ( cxx_count_function_parameters(&marked_count, &member_out->type_header, 0) == 2 )
      size_argument = make_typed_constant(descriptor->payload, sizeof_result_type);
    else
      size_argument = 0;
    callee_node = make_symbol_value((SdsDerivationEntry *)member_out, &operator_type, 0);
    if ( path_out )
      descriptor = (SdsSymbol *)ccm_function_descriptor(path_out + 3);
    name_lookup_cache.depth = 0;
    cxx_push_class_scope(&name_lookup_cache, descriptor);
    argument_tree = copy_expression_tree(node);
    if ( size_argument )
      argument_tree = make_comma_expression(EXPR_COMMA_KEEP_OPERANDS, argument_tree, size_argument);
    argument_treea = (SdsExpression *)cxx_resolve_member_call(&member_out, &callee_node->type_header, argument_tree, 0, 0, 0);
    diagnostic_function_symbol = member_out;
    zero_constant = make_int_constant(0);
    null_result = backend_convert_expression_type(zero_constant, &void_type_header);
    class_delete_call = bcall(argument_treea, callee_node);
    return make_conditional(node, class_delete_call, null_result);
  }
  else
  {
    member_out = (SdsSymbol *)ccm_find_internal_symbol(0);
    if ( !member_out )
    {
      if ( !operator_delete_function_type.kind_qualifiers )
      {
        push_numbered_scope();
        global_delete_formals = cxx_begin_function_descriptor(0);
        argument_bytes = cxx_append_parameter_type(&cxx_void_pointer_type, operator_delete_pointer_argument_name, 0);
        cxx_end_function_descriptor(global_delete_formals, argument_bytes);
        advance_counter();
        operator_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
        operator_type.derivation_count = 1;
        operator_type.derivation_index = 0;
        allocate_derivation_table((int *)&operator_type.derivation_table, 1);
        set_derivation_at((int)&operator_type, 0, 2, (int)global_delete_formals);
        copy_words8(&operator_delete_function_type, &operator_type);
        mark_parameters(&operator_delete_function_type);
      }
      member_out = (SdsSymbol *)declare_implicit_with_storage(&operator_delete_function_type, 0, 1, 2);
    }
    copy_words8(&operator_type, &member_out->type_header.kind_qualifiers);
    diagnostic_function_symbol = member_out;
    global_delete_callee = make_symbol_value((SdsDerivationEntry *)member_out, &operator_type, 0);
    global_pointer_argument = backend_convert_expression_type(node, &cxx_void_pointer_type);
    return bcall(global_pointer_argument, global_delete_callee);
  }
}
