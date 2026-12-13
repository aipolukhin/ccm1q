/* Builds destruction for a declared object and records it for parameter, module or guarded static cleanup. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *input_type);
extern SdsTypeDescriptor *__cdecl cxx_underlying_class_descriptor(unsigned int *original_type);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl base_type_is_array(SdsTypeHeader *);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_address_of(SdsExpression *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char, int);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern int __cdecl cxx_build_vector_destructor(unsigned int *object_expression, SdsTypeHeader *type_header, int destructor_flags);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression);
extern SdsExpression *__cdecl cxx_build_implicit_object_call(SdsSymbol *method_record, SdsExpression *object_expression, SdsExpression *argument_tree, unsigned int *result_flags_address);
extern int __cdecl check_const_assignments(int);
extern SdsExpression *__cdecl effects_of(int);
extern SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *descriptor, SdsExpression *object_expression, char destructor_flags, int call_existing_destructor, unsigned int *cleanup_flags);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsTypeHeader void_type_header;
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_parameter_destructors;
extern SdsSymbol *__cdecl set_reverse_compiler_list_entry(SdsNameListBlock *block, int index, int count, SdsSymbol *value);
extern int local_frame_bytes;
extern int cxx_parameter_destructor_count;
extern SdsNameListBlock *cxx_static_destructor_list;
extern SdsExpression *__cdecl cxx_make_static_initializer_guard(SdsSymbol *);
extern SdsAction *__cdecl add_or_note_expression(int);
extern SdsNameListBlock *initializer_pending_count;
extern SdsNameListBlock *cxx_local_static_dtors;
extern SdsSymbol *ccm1q_ref_symbol_out;
int __cdecl cxx_queue_declared_object_destructor(SdsSymbol *symbol, int scope_kind);

int __cdecl cxx_queue_declared_object_destructor(SdsSymbol *symbol, int scope_kind)
{
  SdsExpression *variable_node;
  SdsExpression *symbol_node;
  SdsExpression *synthesized_object;
  SdsExpression *declared_object;
  SdsExpression *destructor_call;
  int recorded_call;
  SdsExpression *zero_constant;
  SdsExpression *lowered_destructor;
  SdsExpression *guard_assignment;
  SdsExpression *destructor_argument;
  SdsExpression *lowered_zero;
  unsigned int cleanup_flags;
  SdsExpression *node;
  int guard_created;
  SdsTypeHeader type_header;
  SdsTypeHeader *object_type;
  SdsSymbol *declaring_class;
  SdsSymbol *member_record;

  copy_words8((unsigned int *)&type_header, (const unsigned int *)&symbol->type_header);
  if ( !cxx_type_needs_destruction(&type_header) )
    return 0;
  if ( base_type_is_array(&type_header) )
    declaring_class = (SdsSymbol *)cxx_underlying_class_descriptor(&type_header);
  else
    declaring_class = (SdsSymbol *)struct_descriptor(&type_header);
  if ( symbol->record_class == SDS_SYMBOL_FRAME_OBJECT )
  {
    variable_node = make_variable_node((int)symbol);
    object_type = (SdsTypeHeader *)make_address_of(variable_node);
  }
  else
  {
    symbol_node = make_symbol_value((SdsDerivationEntry *)symbol, &type_header, 0);
    object_type = (SdsTypeHeader *)make_address_of_function((int)symbol_node);
  }
  if ( ccm_qualifier_test(&type_header, 0xC0u, 3u) )
  {
    clear_qualifiers(&type_header, 192, 3);
    make_pointer_type(&type_header, object_type);
  }
  if ( base_type_is_array(&type_header) )
  {
    member_record = cxx_find_class_destructor(declaring_class);
    if ( member_record )
      cxx_check_member_access(member_record, 0, declaring_class, 0, 0, 0, 0);
    node = (SdsExpression *)cxx_build_vector_destructor(object_type, &type_header, 0);
  }
  else
  {
    cleanup_flags = 0;
    member_record = cxx_find_class_destructor(declaring_class);
    if ( member_record )
    {
      cxx_check_member_access(member_record, 0, declaring_class, 0, 0, 0, 0);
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
      lowered_zero = backend_convert_expression_type(zero_constant, &void_type_header);
      lowered_destructor = backend_convert_expression_type(node, &void_type_header);
      node = make_conditional((SdsExpression *)object_type, lowered_destructor, lowered_zero);
    }
  }
  guard_created = 0;
  if ( node )
  {
    if ( symbol->record_class == SDS_SYMBOL_FRAME_OBJECT )
    {
      symbol->flags |= 2u;
      if ( cxx_parameter_destructor_count <= local_frame_bytes )
        append_symbol_to_block_list((SdsSymbol *)node, &cxx_parameter_destructors);
      else
        set_reverse_compiler_list_entry(
          cxx_parameter_destructors,
          local_frame_bytes,
          cxx_parameter_destructor_count,
          (SdsSymbol *)node);
      if ( cxx_parameter_destructor_count < ++local_frame_bytes )
        cxx_parameter_destructor_count = local_frame_bytes;
    }
    else if ( scope_kind == 1 )
    {
      append_symbol_to_block_list((SdsSymbol *)node, &cxx_static_destructor_list);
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
      append_symbol_to_block_list(ccm1q_ref_symbol_out, &cxx_local_static_dtors);
    }
  }
  return guard_created;
}
