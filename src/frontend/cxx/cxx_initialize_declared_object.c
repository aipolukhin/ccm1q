/* Builds constructor expressions for an object declaration and calls the destruction bookkeeping for its scope. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsSymbol *cxx_current_class;
extern SdsClassLookupState name_lookup_cache;
extern int cxx_explicit_scope;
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
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern int __cdecl cxx_default_construct_array(int destination_object, SdsTypeHeader *array_type, int construction_mode);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree);
extern int __cdecl cxx_has_virtual_base(SdsSymbol *class_or_base);
extern SdsExpression *__cdecl cxx_call_with_implicit_object(SdsSymbol *method_record, SdsExpression *object_expression, SdsExpression *argument_tree);
extern int __cdecl check_const_assignments(int);
extern SdsExpression *__cdecl effects_of(int);
extern SdsExpression *__cdecl cxx_synthesize_default_constructor(SdsSymbol *descriptor, SdsExpression *object_expression, int constructor_mode);
extern SdsNameListBlock *initializer_pending_count;
extern SdsAction *__cdecl add_or_note_expression(int);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_static_constructor_list;
extern SdsSymbol *initializer_symbol;
extern int initializer_aggregate;
extern void finish_initializer();
extern int __cdecl cxx_queue_declared_object_destructor(SdsSymbol *, int);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type);
extern unsigned int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header);
int __cdecl cxx_initialize_declared_object(SdsSymbol *declared_record, int scope_kind);

int __cdecl cxx_initialize_declared_object(SdsSymbol *declared_record, int scope_kind)
{
  int cleanup_result;
  SdsExpression *variable_node;
  SdsExpression *symbol_node;
  SdsExpression *empty_virtual_base_mode;
  SdsExpression *constructor_call;
  int recorded_call;
  SdsSymbol *saved_current_class;
  int construction_or_destruction;
  SdsExpression *argument_tree;
  SdsExpression *constructor_expression;
  SdsTypeHeader type_header;
  SdsTypeHeader *object_type;
  SdsSymbol *descriptor;
  SdsSymbol *member_record;

  copy_words8((unsigned int *)&type_header, (const unsigned int *)&declared_record->type_header);
  saved_current_class = cxx_current_class;
  /* At depth zero the original reads the lookup header word itself. */
  if ( !cxx_current_class && cxx_explicit_scope && name_lookup_cache.depth >= 0 )
    cxx_current_class = name_lookup_cache.depth
      ? name_lookup_cache.scopes[name_lookup_cache.depth - 1]
      : (SdsSymbol *)((unsigned int)name_lookup_cache.reserved << 16);
  if ( cxx_is_constructed_aggregate(&type_header) || cxx_is_array_of_constructed_type(&type_header) )
  {
    if ( base_type_is_array(&type_header) )
      descriptor = (SdsSymbol *)cxx_underlying_class_descriptor(&type_header);
    else
      descriptor = (SdsSymbol *)struct_descriptor(&type_header);
    if ( declared_record->record_class == SDS_SYMBOL_FRAME_OBJECT )
    {
      variable_node = make_variable_node((int)declared_record);
      object_type = (SdsTypeHeader *)make_address_of(variable_node);
    }
    else
    {
      symbol_node = make_symbol_value((SdsDerivationEntry *)declared_record, &type_header, 0);
      object_type = (SdsTypeHeader *)make_address_of_function((int)symbol_node);
    }
    if ( ccm_qualifier_test(&type_header, 0xC0u, 3u) )
    {
      clear_qualifiers(&type_header, 192, 3);
      make_pointer_type(&type_header, object_type);
    }
    if ( base_type_is_array(&type_header) )
    {
      member_record = first_constructor_record(descriptor);
      if ( member_record )
        cxx_check_member_access(member_record, 0, descriptor, 0, 0, 0, 0);
      constructor_expression = (SdsExpression *)cxx_default_construct_array((int)object_type, &type_header, 0);
    }
    else
    {
      member_record = first_constructor_record(descriptor);
      if ( member_record )
      {
        cxx_check_member_access(member_record, 0, descriptor, 0, 0, 0, 0);
        argument_tree = 0;
        if ( cxx_has_virtual_base(descriptor) )
        {
          empty_virtual_base_mode = make_int_constant(0);
          argument_tree = cxx_prepend_call_argument((unsigned int)empty_virtual_base_mode, 0);
        }
        constructor_call = cxx_call_with_implicit_object(member_record, (SdsExpression *)object_type, argument_tree);
        recorded_call = check_const_assignments((int)constructor_call);
        constructor_expression = effects_of(recorded_call);
      }
      else
      {
        constructor_expression = cxx_synthesize_default_constructor(descriptor, (SdsExpression *)object_type, 0);
      }
    }
    initializer_pending_count = 0;
    if ( constructor_expression )
    {
      if ( declared_record->record_class == SDS_SYMBOL_FRAME_OBJECT )
      {
        add_or_note_expression((int)constructor_expression);
        declared_record->flags |= 2u;
      }
      else if ( scope_kind == 1 )
      {
        append_symbol_to_block_list((SdsSymbol *)constructor_expression, &cxx_static_constructor_list);
      }
      else
      {
        initializer_symbol = declared_record;
        append_symbol_to_block_list((SdsSymbol *)constructor_expression, &initializer_pending_count);
        initializer_aggregate = 0;
        finish_initializer();
      }
    }
    construction_or_destruction = cxx_queue_declared_object_destructor((SdsSymbol *)declared_record, scope_kind) || constructor_expression;
    cxx_current_class = saved_current_class;
    return construction_or_destruction;
  }
  else
  {
    initializer_pending_count = 0;
    cleanup_result = cxx_queue_declared_object_destructor((SdsSymbol *)declared_record, scope_kind);
    cxx_current_class = saved_current_class;
  }
  return cleanup_result;
}
