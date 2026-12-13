/* Finds a class constructor or synthesizes one and constructs the vector initialization expression. */
#include "compiler_abi.h"
extern unsigned int __cdecl cxx_underlying_class_descriptor(SdsTypeHeader *);
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern char identifier_text;
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_no_default_constructor_defined_f[];
extern char __cdecl cxx_replay_member_access(SdsSymbol *pending_member, SdsSymbol *resolved_member);
extern int __cdecl make_tagged_type(int, int);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsSymbol *__cdecl cxx_find_virtual_cast_thunk(SdsSymbol *, int);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern unsigned int __cdecl cxx_synthesize_default_constructor(SdsSymbol *descriptor, SdsExpression *, unsigned int);
extern SdsSymbol *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeader *, int, SdsSymbol *);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int, unsigned int);
extern unsigned int __cdecl cxx_call_operator_new(SdsExpression *argument_tree, SdsSymbol *class_record);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *input_type);
extern unsigned int __cdecl cxx_copy_stable_object_expression(SdsExpression *);
extern SdsTypeHeader *sizeof_result_type;
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned int __cdecl cxx_build_vector_new_delete_call(unsigned int, SdsSymbol *class_record, SdsSymbol *symbol, SdsExpression *node, SdsExpression *, int);
int __cdecl cxx_build_vector_constructor(SdsExpression *destination_object, SdsTypeHeader *type_header, int construction_mode, unsigned int existing_arguments);

int __cdecl cxx_build_vector_constructor(SdsExpression *destination_object, SdsTypeHeader *type_header, int construction_mode, unsigned int existing_arguments)
{
  char *class_name;
  SdsExpression *null_constant;
  SdsExpression *copied_allocation_size;
  SdsExpression *stable_destination;
  unsigned int array_bytes;
  SdsTypeHeader *size_type;
  SdsSymbol *member_record;
  int encoded_parameter_count;
  int marked_count;
  SdsSymbol *element_constructor;
  SdsExpression *vector_extent;
  int saved_identifier_first_byte;
  SdsExpression *initial_arguments;
  SdsTypeHeader source;
  int required_parameter_count;
  SdsSymbol *descriptor;
  SdsSymbol *record;
  int hidden_constructor_parameter_count;

  descriptor = (SdsSymbol *)cxx_underlying_class_descriptor(type_header);
  record = first_constructor_record(descriptor);
  if ( record )
  {
    member_record = record;
    cxx_check_member_access(record, 0, descriptor, 0, 0, 0, 0);
    hidden_constructor_parameter_count = cxx_find_virtual_base_list(descriptor) != 0;
    saved_identifier_first_byte = identifier_text;
    identifier_text = 0;
    do
    {
      encoded_parameter_count = cxx_count_function_parameters(&marked_count, &record->type_header, 8u);
      if ( encoded_parameter_count < 0 )
        required_parameter_count = -(encoded_parameter_count + 1) - marked_count;
      else
        required_parameter_count = encoded_parameter_count - marked_count;
      if ( required_parameter_count == hidden_constructor_parameter_count )
        break;
      record = cxx_next_same_name_in_scope(record, 0);
    }
    while ( record );
    identifier_text = saved_identifier_first_byte;
    if ( !record )
    {
      class_name = cxx_class_name_text(descriptor);
      report_error_with_text(str_no_default_constructor_defined_f, (int)class_name);
    }
    cxx_replay_member_access(member_record, record);
  }
  make_tagged_type((int)&source, (int)descriptor);
  make_pointer_type(&source, &source);
  element_constructor = record;
  if ( !record || marked_count || hidden_constructor_parameter_count )
  {
    element_constructor = cxx_find_virtual_cast_thunk(descriptor, 1);
    if ( !element_constructor )
    {
      if ( !record )
      {
        null_constant = make_int_constant(0);
        initial_arguments = backend_convert_expression_type(null_constant, &source);
        vector_extent = (SdsExpression *)cxx_synthesize_default_constructor(descriptor, initial_arguments, 0);
        if ( !vector_extent )
          return 0;
      }
      element_constructor = cxx_create_virtual_cast_thunk(&source, 1, record);
    }
  }
  if ( construction_mode )
  {
    if ( existing_arguments )
    {
      copied_allocation_size = copy_expression_tree(destination_object);
      initial_arguments = cxx_prepend_call_argument((unsigned int)copied_allocation_size, existing_arguments);
      initial_arguments = (SdsExpression *)cxx_call_operator_new(initial_arguments, 0);
    }
    else
    {
      initial_arguments = make_typed_constant(0, &source);
    }
    vector_extent = destination_object;
    ccm_header_base_step(&source, &source);
    construction_mode = cxx_type_needs_destruction(&source);
  }
  else
  {
    stable_destination = (SdsExpression *)cxx_copy_stable_object_expression(destination_object);
    initial_arguments = backend_convert_expression_type(stable_destination, &source);
    size_type = sizeof_result_type;
    array_bytes = backend_type_size_bytes(type_header);
    vector_extent = make_typed_constant(array_bytes, size_type);
  }
  return cxx_build_vector_new_delete_call(0, descriptor, element_constructor, initial_arguments, vector_extent, construction_mode);
}
