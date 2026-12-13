/* Builds destruction expressions for by-value class parameters, reverses their order and saves the number of queued expressions. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsNameListBlock *cxx_parameter_destructors;
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader function_type;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsExpression *__cdecl make_address_of(SdsExpression *);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char, int);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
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
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *input_type);
extern int cxx_parameter_destructor_count;
extern int local_frame_bytes;
int __cdecl cxx_queue_parameter_destructors(void);

int __cdecl cxx_queue_parameter_destructors(void)
{
  SdsExpression *parameter_reference;
  SdsExpression *declared_object;
  SdsExpression *destructor_call;
  int normalized_call;
  SdsExpression *synthesized_object;
  SdsExpression *zero_constant;
  SdsExpression *lowered_destructor;
  SdsExpression *destructor_argument;
  SdsExpression *lowered_zero;
  SdsNameListBlock *block;
  int index;
  unsigned int cleanup_result;
  int destructor_count;
  SdsNameListBlock *destruction_blocks;
  SdsExpression *destruction_expression;
  SdsTypeHeader *parameter_object_type;
  SdsTypeHeader parameter_type;
  SdsSymbol *parameter;
  SdsSymbol *declaring_class;
  SdsSymbol *member_record;
  SdsSymbol *cursor;

  cxx_parameter_destructors = 0;
  destruction_blocks = 0;
  destructor_count = 0;
  cursor = (SdsSymbol *)ccm_function_descriptor(&function_type);
  while ( 1 )
  {
    parameter = *next_parameter_record(&cursor, &cursor);
    if ( parameter->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    if ( cxx_type_needs_destruction(&parameter->type_header) )
    {
      cleanup_result = 0;
      declaring_class = (SdsSymbol *)struct_descriptor(&cursor->type_header);
      parameter_reference = make_variable_node((int)cursor);
      parameter_object_type = (SdsTypeHeader *)make_address_of(parameter_reference);
      if ( ccm_qualifier_test(&cursor->type_header, 0xC0u, 3u) )
      {
        copy_words8((unsigned int *)&parameter_type, (const unsigned int *)&cursor->type_header);
        clear_qualifiers(&parameter_type, 192, 3);
        make_pointer_type(&parameter_type, parameter_object_type);
      }
      member_record = cxx_find_class_destructor(declaring_class);
      if ( member_record )
      {
        cxx_check_member_access(member_record, 0, declaring_class, 0, 0, 0, 0);
        destructor_argument = make_int_constant(2u);
        declared_object = cxx_copy_stable_object_expression(parameter_object_type);
        destructor_call = cxx_build_implicit_object_call(member_record, declared_object, destructor_argument, &cleanup_result);
        normalized_call = check_const_assignments((int)destructor_call);
        destruction_expression = effects_of(normalized_call);
      }
      else
      {
        synthesized_object = cxx_copy_stable_object_expression(parameter_object_type);
        destruction_expression = cxx_synthesize_destructor(declaring_class, synthesized_object, 2, 0, &cleanup_result);
      }
      if ( cleanup_result )
      {
        zero_constant = make_int_constant(0);
        lowered_zero = backend_convert_expression_type(zero_constant, &void_type_header);
        lowered_destructor = backend_convert_expression_type(destruction_expression, &void_type_header);
        destruction_expression = make_conditional((SdsExpression *)parameter_object_type, lowered_destructor, lowered_zero);
      }
      if ( destruction_expression )
      {
        ++destructor_count;
        append_symbol_to_block_list((SdsSymbol *)destruction_expression, &destruction_blocks);
      }
    }
  }
  if ( destructor_count )
  {
    for ( block = destruction_blocks; block; block = block->next )
    {
      for ( index = block->count - 1; index >= 0; --index )
      {
        destruction_expression = (SdsExpression *)block->records[index];
        append_symbol_to_block_list((SdsSymbol *)destruction_expression, &cxx_parameter_destructors);
      }
    }
  }
  cxx_parameter_destructor_count = destructor_count;
  local_frame_bytes = destructor_count;
  return destructor_count;
}
