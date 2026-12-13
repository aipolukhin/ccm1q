/* Builds a thunk argument tree from the object, virtual-table offset and slot, then emits the virtual dispatch helper call. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsAction *add_scope_begin();
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern char str_vfcall[];
extern int __cdecl ccm_find_internal_symbol(char);
extern short push_numbered_scope();
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char str_virtual_call_helper_parameter[4];
extern SdsDerivationEntry *__cdecl cxx_default_function_derivation_table();
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern void advance_counter();
extern int *__cdecl allocate_derivation_table(int *, short);
extern unsigned int __cdecl mark_parameters(SdsTypeHeader *type_header);
extern int __cdecl declare_implicit_with_storage(SdsTypeHeader *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class);
extern int cxx_virtual_call_thunk_member;
extern int __cdecl cxx_vtable_pointer_offset(SdsSymbol *);
extern int cxx_virtual_call_thunk_class;
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int, SdsTypeHeader *);
extern ccm1q_expression_view *__cdecl make_addition_expression(ccm1q_expression_view *first, ccm1q_expression_view *second);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl convert_call_argument(SdsExpression *argument_tree, int *argument_bytes, void **formal_cursor, int *argument_ordinal);
extern int __cdecl parameter_bytes(SdsSymbol *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_typed_node(int opcode, SdsExpression *left, SdsExpression *right, unsigned int flags_or_third, SdsTypeHeader *result_type);
extern SdsAction *__cdecl add_statement_expression(int);
extern SdsAction *add_scope_end();
int __cdecl cxx_emit_virtual_call_thunk(int mode);

int __cdecl cxx_emit_virtual_call_thunk(int mode)
{
  (void)mode;
  int this_symbol_index;
  SdsExpression *this_symbol_node;
  SdsExpression *this_argument_node;
  SdsExpression *offset_pair;
  SdsExpression *wrapped_offset_pair;
  SdsExpression *slot_pair;
  SdsSymbol *helper_formals;
  SdsExpression *helper_designator;
  unsigned int vtable_argument_offset;
  unsigned int helper_argument_layout;
  SdsExpression *virtual_slot_node;
  SdsDerivationEntry *new_helper_derivation;
  unsigned int virtual_slot;
  /* The existing-helper path of the original leaves this slot unwritten. */
  int argument_bytes = 0;
  SdsDerivationEntry *helper_derivation;
  SdsExpression *argument_tree;
  SdsTypeHeader offset_type;
  int argument_ordinal;
  unsigned int vtable_offset;
  SdsTypeHeader helper_type;
  int dispatch_helper;
  int helper_parameter;
  void *formal_cursor;

  add_scope_begin();
  lib_strcpy(&identifier_text, str_vfcall);
  dispatch_helper = ccm_find_internal_symbol(0);
  if ( !dispatch_helper )
  {
    argument_bytes = 0;
    push_numbered_scope();
    ccm_create_internal_symbol((int *)&formal_cursor, 0, SDS_SYMBOL_FORMAL_LIST, 0);
    helper_parameter = *ccm_create_internal_symbol(&dispatch_helper, str_virtual_call_helper_parameter, SDS_SYMBOL_FRAME_OBJECT, 0);
    helper_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
    helper_type.derivation_count = 2;
    helper_type.derivation_table = cxx_default_function_derivation_table();
    helper_type.derivation_index = -4;
    copy_words8((unsigned int *)(helper_parameter + 24), (const unsigned int *)&helper_type);
    allocate_member_offset(&argument_bytes, &helper_type, 3, 0);
    ccm_create_internal_symbol(&dispatch_helper, 0, SDS_SYMBOL_FORMAL_END, 0);
    advance_counter();
    *((unsigned int *)formal_cursor + 1) = (4 * argument_bytes) & 0x1FFFC | 3;
    allocate_derivation_table((int *)&helper_derivation, 1);
    new_helper_derivation = helper_derivation;
    helper_derivation->kind_or_flags = 2;
    new_helper_derivation->polymorphic_payload = (unsigned int)formal_cursor;
    helper_type.derivation_count = 1;
    helper_type.derivation_table = helper_derivation;
    helper_type.derivation_index = 0;
    mark_parameters(&helper_type);
    dispatch_helper = declare_implicit_with_storage(&helper_type, 0, 1, 0);
  }
  virtual_slot = (unsigned short)*(unsigned int *)(cxx_virtual_call_thunk_member + 4);
  vtable_offset = cxx_vtable_pointer_offset((SdsSymbol *)cxx_virtual_call_thunk_class);
  helper_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
  helper_type.derivation_count = 2;
  helper_type.derivation_table = cxx_default_function_derivation_table();
  helper_type.derivation_index = -4;
  make_pointer_type(&helper_type, &offset_type);
  helper_type.kind_qualifiers = CCM1Q_TYPE_KIND_LONG;
  helper_type.derivation_count = 0;
  virtual_slot_node = make_typed_constant(virtual_slot, &helper_type);
  vtable_argument_offset = vtable_offset;
  this_symbol_index = cxx_this_symbol();
  this_symbol_node = make_variable_node(this_symbol_index);
  this_argument_node = make_indirection(this_symbol_node);
  offset_pair = (SdsExpression *)cxx_make_offset_argument_pair(this_argument_node, vtable_argument_offset, &offset_type);
  wrapped_offset_pair = make_indirection(offset_pair);
  slot_pair = (SdsExpression *)make_addition_expression((ccm1q_expression_view *)wrapped_offset_pair, (ccm1q_expression_view *)virtual_slot_node);
  argument_tree = make_indirection(slot_pair);
  formal_cursor = (void *)ccm_function_descriptor((SdsTypeHeader *)(dispatch_helper + 24));
  argument_ordinal = 1;
  argument_tree = convert_call_argument(argument_tree, &argument_bytes, &formal_cursor, &argument_ordinal);
  helper_type.derivation_count = 0;
  helper_formals = (SdsSymbol *)ccm_function_descriptor((SdsTypeHeader *)(dispatch_helper + 24));
  helper_argument_layout = parameter_bytes(helper_formals);
  helper_designator = make_symbol_value((SdsDerivationEntry *)dispatch_helper, (SdsTypeHeader *)(dispatch_helper + 24), 0);
  argument_tree = make_typed_node(EXPR_CALL_WITH_ARGUMENTS, argument_tree, helper_designator, helper_argument_layout, &helper_type);
  add_statement_expression((int)argument_tree);
  add_scope_end();
  return 0;
}
