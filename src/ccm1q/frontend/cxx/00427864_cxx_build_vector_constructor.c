/* 00427864 cxx_build_vector_constructor (READ: IDA. Finds a class constructor or synthesizes one and constructs the vector initialization expression.) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl cxx_underlying_class_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_0042f862");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_no_default_constructor_defined_f[] __asm__("s_no_default_constructor_defined_f_004a501c");
extern char __cdecl cxx_replay_member_access(SdsNominalRecordCandidate *pending_member, SdsNominalRecordCandidate *resolved_member) __asm__("FUN_0040195d");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_cast_thunk(SdsNominalRecordCandidate *, int) __asm__("FUN_0047f2d6");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern _DWORD __cdecl cxx_synthesize_default_constructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *, _DWORD) __asm__("FUN_00427d8e");
extern SdsNominalRecordCandidate *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeaderCandidate *, int, SdsNominalRecordCandidate *) __asm__("FUN_0047f36d");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int a1, unsigned int a2) __asm__("FUN_00414a34");
extern _DWORD __cdecl cxx_call_operator_new(SdsNodeCandidate *argument_tree, SdsNominalRecordCandidate *class_record) __asm__("FUN_004606e0");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *input_type) __asm__("FUN_0043a8b0");
extern _DWORD __cdecl cxx_copy_stable_object_expression(SdsNodeCandidate *) __asm__("FUN_0042c2b1");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern _DWORD __cdecl cxx_build_vector_new_delete_call(_DWORD, SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate *symbol, SdsNodeCandidate *node, SdsNodeCandidate *, int) __asm__("FUN_00460b89");
int __cdecl cxx_build_vector_constructor(SdsNodeCandidate *destination_object, SdsTypeHeaderCandidate *type_header, int construction_mode, unsigned int existing_arguments) __asm__("FUN_00427864");

int __cdecl cxx_build_vector_constructor(SdsNodeCandidate *destination_object, SdsTypeHeaderCandidate *type_header, int construction_mode, unsigned int existing_arguments)
{
  char *class_name;
  SdsNodeCandidate *null_constant;
  SdsNodeCandidate *copied_allocation_size;
  SdsNodeCandidate *stable_destination;
  unsigned int array_bytes;
  SdsTypeHeaderCandidate *size_type;
  SdsNominalRecordCandidate *member_record;
  int encoded_parameter_count;
  int marked_count;
  SdsNominalRecordCandidate *element_constructor;
  SdsNodeCandidate *vector_extent;
  int saved_identifier_first_byte;
  SdsNodeCandidate *initial_arguments;
  SdsTypeHeaderCandidate source;
  int required_parameter_count;
  SdsNominalRecordCandidate *descriptor;
  SdsNominalRecordCandidate *record;
  int hidden_constructor_parameter_count;

  descriptor = (SdsNominalRecordCandidate *)cxx_underlying_class_descriptor(type_header);
  record = first_constructor_record(descriptor);
  if ( record )
  {
    member_record = record;
    cxx_check_member_access(record, 0, descriptor, nullptr, 0, nullptr, 0);
    hidden_constructor_parameter_count = cxx_find_virtual_base_list(descriptor) != nullptr;
    saved_identifier_first_byte = identifier_text;
    identifier_text = 0;
    do
    {
      encoded_parameter_count = cxx_count_function_parameters(&marked_count, &record->type_header_18, 8u);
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
        vector_extent = (SdsNodeCandidate *)cxx_synthesize_default_constructor(descriptor, initial_arguments, 0);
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
      initial_arguments = (SdsNodeCandidate *)cxx_call_operator_new(initial_arguments, nullptr);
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
    stable_destination = (SdsNodeCandidate *)cxx_copy_stable_object_expression(destination_object);
    initial_arguments = backend_convert_expression_type(stable_destination, &source);
    size_type = sizeof_result_type;
    array_bytes = backend_type_size_bytes(type_header);
    vector_extent = make_typed_constant(array_bytes, size_type);
  }
  return cxx_build_vector_new_delete_call(0, descriptor, element_constructor, initial_arguments, vector_extent, construction_mode);
}
