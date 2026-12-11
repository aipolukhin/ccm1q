/* 00428b78 cxx_build_vector_copy (READ: IDA. Selects or creates a class copy helper and builds the vector apply call.) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl cxx_underlying_class_descriptor(_DWORD *original_type) __asm__("FUN_0042f862");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_assignment(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d9fc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_constructor(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041daf6");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_cast_thunk(SdsNominalRecordCandidate *, int) __asm__("FUN_0047f2d6");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl cxx_synthesize_copy_operation(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *a2, SdsNodeCandidate *type_header, int a4, int a5) __asm__("FUN_004281c1");
extern SdsNominalRecordCandidate *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeaderCandidate *, int, SdsNominalRecordCandidate *) __asm__("FUN_0047f36d");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression) __asm__("FUN_0042c2b1");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsNodeCandidate *__cdecl cxx_build_vector_apply_call(SdsNodeCandidate *node, SdsNodeCandidate *counterpart, int element_size, int array_bytes, SdsNominalRecordCandidate *symbol, SdsNominalRecordCandidate *class_record) __asm__("FUN_00460eb3");
SdsNodeCandidate *__cdecl cxx_build_vector_copy(SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object, SdsTypeHeaderCandidate *type_header, int assignment_operation) __asm__("FUN_00428b78");

SdsNodeCandidate *__cdecl cxx_build_vector_copy(SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object, SdsTypeHeaderCandidate *type_header, int assignment_operation)
{
  SdsNodeCandidate *destination_probe_copy;
  SdsNodeCandidate *source_probe_copy;
  SdsNodeCandidate *source_probe_address;
  SdsNodeCandidate *converted_probe_address;
  SdsNodeCandidate *stable_destination;
  SdsNodeCandidate *source_address;
  SdsNodeCandidate *stable_source_address;
  int array_bytes;
  SdsNodeCandidate *probe_source_lvalue;
  SdsNodeCandidate *converted_source;
  SdsNominalRecordCandidate *copy_helper;
  SdsNodeCandidate *converted_destination;
  SdsTypeHeaderCandidate target_type;
  int thunk_kind;
  SdsNominalRecordCandidate *descriptor;
  SdsNominalRecordCandidate *declared_copy_method;
  int needs_thunk = 1;

  descriptor = (SdsNominalRecordCandidate *)cxx_underlying_class_descriptor((_DWORD *)type_header);
  make_tagged_type((int)&target_type, (int)descriptor);
  make_pointer_type(&target_type, &target_type);
  if ( assignment_operation )
    declared_copy_method = cxx_find_copy_assignment(descriptor);
  else
    declared_copy_method = cxx_find_copy_constructor(descriptor);
  if ( declared_copy_method && !assignment_operation )
  {
    int marked_count;
    copy_helper = cxx_find_virtual_base_list(descriptor);
    cxx_count_function_parameters(&marked_count, &declared_copy_method->type_header_18, 8u);
    needs_thunk = marked_count || copy_helper;
  }
  /* The PE always reaches 00428c68 for assignment. The sole caller first
     checks the array type and leaves return address 0048594f in the word
     tested at 00428c54. Only construction uses the formal count above. */
  if ( needs_thunk )
  {
    thunk_kind = assignment_operation ? 4 : 3;
    copy_helper = cxx_find_virtual_cast_thunk(descriptor, thunk_kind);
    if ( !copy_helper )
    {
      if ( !declared_copy_method )
      {
        destination_probe_copy = backend_copy_expression_node(destination_object);
        converted_destination = backend_convert_expression_type(destination_probe_copy, &target_type);
        source_probe_copy = backend_copy_expression_node(source_object);
        source_probe_address = make_address_of_function((int)source_probe_copy);
        converted_probe_address = backend_convert_expression_type(source_probe_address, &target_type);
        probe_source_lvalue = make_indirection(converted_probe_address);
        if ( !cxx_synthesize_copy_operation(descriptor, converted_destination, probe_source_lvalue, 0, assignment_operation) )
          return nullptr;
      }
      copy_helper = cxx_create_virtual_cast_thunk(&target_type, thunk_kind, declared_copy_method);
    }
  }
  stable_destination = cxx_copy_stable_object_expression((_DWORD *)destination_object);
  converted_destination = backend_convert_expression_type(stable_destination, &target_type);
  source_address = make_address_of_function((int)source_object);
  stable_source_address = cxx_copy_stable_object_expression((_DWORD *)source_address);
  converted_source = backend_convert_expression_type(stable_source_address, &target_type);
  array_bytes = backend_type_size_bytes(type_header);
  return cxx_build_vector_apply_call(converted_destination, converted_source, *(_DWORD *)&descriptor->flags_04, array_bytes, copy_helper, descriptor);
}
