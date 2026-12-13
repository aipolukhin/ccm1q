/* Builds the adjustment-helper call for a method symbol and compiles it as a synthesized function. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern int scope_stack_top;
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_dovfthk[];
extern char str_this_adj[];
extern int __cdecl ccm_find_internal_symbol(char);
extern short push_numbered_scope();
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char str_adjustment_helper_first_parameter[4];
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsTypeHeader *sizeof_result_type;
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern char str_adjustment_helper_second_parameter[8];
extern SdsDerivationEntry *__cdecl cxx_default_function_derivation_table();
extern void advance_counter();
extern int *__cdecl allocate_derivation_table(int *, short);
extern unsigned int __cdecl mark_parameters(SdsTypeHeader *type_header);
extern int __cdecl declare_implicit_with_storage(SdsTypeHeader *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl convert_call_argument(SdsExpression *argument_tree, int *argument_bytes, void **formal_cursor, int *argument_ordinal);
extern int __cdecl parameter_bytes(SdsSymbol *);
extern SdsExpression *cxx_saved_adjustment_expression;
extern SdsExpression *__cdecl make_typed_node(int opcode, SdsExpression *left, SdsExpression *right, unsigned int flags_or_third, SdsTypeHeader *result_type);
extern char __cdecl cxx_compile_synthesized_function(int, int, SdsSymbol *, SdsDerivationEntry *, int (__cdecl *)(int));
extern int __cdecl cxx_emit_saved_thunk_tree(int);
int __cdecl cxx_emit_this_adjustment_thunk(SdsSymbol *thunk_record);

int __cdecl cxx_emit_this_adjustment_thunk(SdsSymbol *thunk_record)
{
  SdsExpression *adjustment_constant;
  SdsSymbol *helper_formals;
  SdsExpression *helper_designator;
  SdsDerivationEntry *thunk_formals;
  unsigned int helper_argument_layout;
  SdsExpression *target_designator;
  SdsDerivationEntry *new_helper_derivation;
  /* The existing-helper path of the original leaves this slot unwritten. */
  int argument_bytes = 0;
  SdsDerivationEntry *helper_derivation;
  SdsDerivationEntry *target_symbol;
  SdsExpression *argument_tree;
  int argument_ordinal;
  SdsTypeHeader result_type;
  int adjustment_helper;
  SdsSymbol *symbol_view;
  void *formal_cursor;

  symbol_view = thunk_record;
  lib_strcpy(&identifier_text, thunk_record->name);
  if ( cxx_symbol_scope_id(thunk_record) )
  {
    scope_stack_top -= 4;
    *(unsigned short *)scope_stack_top = cxx_symbol_scope_id(symbol_view);
    *(unsigned short *)(scope_stack_top + 2) = 0;
  }
  target_symbol = (SdsDerivationEntry *)find_symbol_of_type(0, (unsigned int *)&symbol_view->type_header);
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
    ccm_create_internal_symbol((int *)&formal_cursor, 0, SDS_SYMBOL_FORMAL_LIST, 0);
    symbol_view = (SdsSymbol *)*ccm_create_internal_symbol(&adjustment_helper, str_adjustment_helper_first_parameter, SDS_SYMBOL_FRAME_OBJECT, 0);
    copy_words8((unsigned int *)&symbol_view->type_header, (const unsigned int *)sizeof_result_type);
    allocate_member_offset(&argument_bytes, sizeof_result_type, 3, 0);
    symbol_view = (SdsSymbol *)*ccm_create_internal_symbol(&adjustment_helper, str_adjustment_helper_second_parameter, SDS_SYMBOL_FRAME_OBJECT, 0);
    result_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
    result_type.derivation_count = 2;
    result_type.derivation_table = cxx_default_function_derivation_table();
    result_type.derivation_index = -4;
    copy_words8((unsigned int *)&symbol_view->type_header, (const unsigned int *)&result_type);
    allocate_member_offset(&argument_bytes, &result_type, 3, 0);
    ccm_create_internal_symbol(&adjustment_helper, 0, SDS_SYMBOL_FORMAL_END, 0);
    advance_counter();
    *((unsigned int *)formal_cursor + 1) = (4 * argument_bytes) & 0x1FFFC | 3;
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
  formal_cursor = (void *)ccm_function_descriptor((SdsTypeHeader *)(adjustment_helper + 24));
  result_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
  result_type.derivation_count = 1;
  result_type.derivation_table = cxx_default_function_derivation_table();
  result_type.derivation_index = 0;
  target_designator = make_symbol_value(target_symbol, &result_type, 0);
  adjustment_constant = make_int_constant(thunk_record->payload);
  argument_tree = make_comma_expression(EXPR_COMMA_KEEP_OPERANDS, adjustment_constant, target_designator);
  argument_ordinal = 1;
  argument_tree = convert_call_argument(argument_tree, &argument_bytes, &formal_cursor, &argument_ordinal);
  result_type.derivation_count = 0;
  helper_formals = (SdsSymbol *)ccm_function_descriptor((SdsTypeHeader *)(adjustment_helper + 24));
  helper_argument_layout = parameter_bytes(helper_formals);
  helper_designator = make_symbol_value((SdsDerivationEntry *)adjustment_helper, (SdsTypeHeader *)(adjustment_helper + 24), 0);
  cxx_saved_adjustment_expression = make_typed_node(EXPR_CALL_WITH_ARGUMENTS, argument_tree, helper_designator, helper_argument_layout, &result_type);
  thunk_formals = cxx_default_function_derivation_table();
  return cxx_compile_synthesized_function(1, 1, thunk_record, thunk_formals, cxx_emit_saved_thunk_tree);
}
