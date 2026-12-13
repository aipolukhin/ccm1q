/* Declares or finds vector_apply and pairs the element pointers, count and copy function for the call. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern short push_numbered_scope();
extern SdsFunctionDescriptor *__cdecl cxx_begin_function_descriptor(int use_scope_mode);
extern int __cdecl cxx_append_parameter_type(SdsTypeHeader *parameter_type, char *name, int argument_bytes);
extern SdsTypeHeader cxx_void_pointer_type;
extern char vector_apply_destination_argument_name[4];
extern char vector_apply_source_argument_name[4];
extern SdsTypeHeader *sizeof_result_type;
extern char vector_apply_element_size_name[4];
extern char vector_apply_extent_name[4];
extern SdsDerivationEntry *__cdecl cxx_make_vector_apply_formals(void);
extern char vector_apply_function_argument_name[4];
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptor *descriptor, int argument_bytes);
extern void advance_counter();
extern int *__cdecl allocate_derivation_table(int *, short);
extern int __cdecl set_derivation_at(int, int, int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsTypeHeader vector_apply_type;
extern unsigned int __cdecl mark_parameters(SdsTypeHeader *type_header);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern char str_vector_apply[];
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern int __cdecl declare_implicit_with_storage(SdsTypeHeader *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class);
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_find_or_declare_qualified_method(SdsSymbol *member_record, SdsClassLookupState *scope);
extern short __cdecl queue_cxx_static_initializer(SdsSymbol *symbol);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern SdsSymbol *diagnostic_function_symbol;
extern SdsExpression *__cdecl bcall(SdsExpression *argument_tree, SdsExpression *callee_node);
SdsExpression *__cdecl cxx_build_vector_apply_call(SdsExpression *node, SdsExpression *counterpart, signed int element_size, int array_bytes, SdsSymbol *symbol, SdsSymbol *class_record);

SdsExpression *__cdecl cxx_build_vector_apply_call(
        SdsExpression *node,
        SdsExpression *counterpart,
        signed int element_size,
        int array_bytes,
        SdsSymbol *symbol,
        SdsSymbol *class_record)
{
  int bytes_with_destination;
  int bytes_with_source;
  int bytes_with_element_size;
  SdsExpression *source_argument;
  SdsExpression *size_argument;
  SdsExpression *element_count;
  SdsExpression *method_value;
  SdsExpression *callback_argument;
  SdsExpression *helper_callee;
  int argument_bytes;
  int argument_bytesa;
  SdsFunctionDescriptor *descriptor;
  SdsExpression *argument_tree;
  SdsExpression *argument_treea;
  SdsExpression *argument_treeb;
  SdsExpression *argument_treec;
  SdsExpression *argument_treed;
  SdsClassLookupState lookup_state;
  SdsTypeHeader target_type;
  SdsTypeHeader parameter_type;
  SdsSymbol *helper_symbol;

  if ( !vector_apply_type.kind_qualifiers )
  {
    push_numbered_scope();
    descriptor = cxx_begin_function_descriptor(0);
    bytes_with_destination = cxx_append_parameter_type(&cxx_void_pointer_type, vector_apply_destination_argument_name, 0);
    bytes_with_source = cxx_append_parameter_type(&cxx_void_pointer_type, vector_apply_source_argument_name, bytes_with_destination);
    bytes_with_element_size = cxx_append_parameter_type(sizeof_result_type, vector_apply_element_size_name, bytes_with_source);
    argument_bytes = cxx_append_parameter_type(sizeof_result_type, vector_apply_extent_name, bytes_with_element_size);
    parameter_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
    parameter_type.derivation_count = 2;
    parameter_type.derivation_index = -4;
    parameter_type.derivation_table = cxx_make_vector_apply_formals();
    argument_bytesa = cxx_append_parameter_type(&parameter_type, vector_apply_function_argument_name, argument_bytes);
    cxx_end_function_descriptor(descriptor, argument_bytesa);
    advance_counter();
    parameter_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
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
    helper_symbol = (SdsSymbol *)declare_implicit_with_storage(&vector_apply_type, 0, 1, 2);
  if ( symbol->record_class == SDS_SYMBOL_MEMBER )
  {
    lookup_state.depth = 0;
    cxx_push_class_scope(&lookup_state, class_record);
    symbol = cxx_find_or_declare_qualified_method(symbol, &lookup_state);
    queue_cxx_static_initializer(symbol);
  }
  target_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
  target_type.derivation_count = 1;
  target_type.derivation_index = -4;
  argument_tree = backend_convert_expression_type(node, &target_type);
  source_argument = backend_convert_expression_type(counterpart, &target_type);
  argument_treea = make_comma_expression(EXPR_COMMA_KEEP_OPERANDS, argument_tree, source_argument);
  size_argument = make_typed_constant(element_size, sizeof_result_type);
  argument_treeb = make_comma_expression(EXPR_COMMA_KEEP_OPERANDS, argument_treea, size_argument);
  parameter_type.kind_qualifiers = 37;
  parameter_type.derivation_count = 0;
  element_count = make_typed_constant(array_bytes / element_size, &parameter_type);
  argument_treec = make_comma_expression(EXPR_COMMA_KEEP_OPERANDS, argument_treeb, element_count);
  parameter_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
  parameter_type.derivation_count = 1;
  parameter_type.derivation_table = cxx_make_vector_apply_formals();
  parameter_type.derivation_index = 0;
  method_value = make_symbol_value((SdsDerivationEntry *)symbol, &parameter_type, 0);
  callback_argument = decay_operand(method_value);
  argument_treed = make_comma_expression(EXPR_COMMA_KEEP_OPERANDS, argument_treec, callback_argument);
  copy_words8(&parameter_type, &helper_symbol->type_header.kind_qualifiers);
  diagnostic_function_symbol = helper_symbol;
  helper_callee = make_symbol_value((SdsDerivationEntry *)helper_symbol, &parameter_type, 0);
  return bcall(argument_treed, helper_callee);
}
