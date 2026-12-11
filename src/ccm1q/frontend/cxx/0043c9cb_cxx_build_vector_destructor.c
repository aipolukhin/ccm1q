/* 0043c9cb cxx_build_vector_destructor (READ: IDA. Finds or synthesizes the class destructor and constructs the vector destruction expression.) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl cxx_underlying_class_descriptor(_DWORD *a1) __asm__("FUN_0042f862");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record) __asm__("FUN_0043ce36");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_cast_thunk(SdsNominalRecordCandidate *, int) __asm__("FUN_0047f2d6");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *a1) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *a2, char a3, BOOL a4, _DWORD *a5) __asm__("FUN_0043c438");
extern SdsNominalRecordCandidate *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeaderCandidate *, int, SdsNominalRecordCandidate *) __asm__("FUN_0047f36d");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern _DWORD __cdecl cxx_build_vector_new_delete_call(int, SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate *symbol, SdsNodeCandidate *node, SdsNodeCandidate *, int) __asm__("FUN_00460b89");
int __cdecl cxx_build_vector_destructor(_DWORD *object_expression, SdsTypeHeaderCandidate *type_header, int destructor_flags) __asm__("FUN_0043c9cb");

int __cdecl cxx_build_vector_destructor(_DWORD *object_expression, SdsTypeHeaderCandidate *type_header, int destructor_flags)
{
  SdsNodeCandidate *object_probe_copy;
  SdsNodeCandidate *stable_probe_address;
  SdsNodeCandidate *stable_object;
  SdsNodeCandidate *array_extent_argument;
  unsigned int array_bytes;
  SdsNominalRecordCandidate *class_destructor;
  SdsNodeCandidate *converted_probe_address;
  SdsNodeCandidate *element_address;
  SdsTypeHeaderCandidate target_type;
  SdsNominalRecordCandidate *class_record;

  class_record = (SdsNominalRecordCandidate *)cxx_underlying_class_descriptor(type_header);
  make_tagged_type((int)&target_type, (int)class_record);
  make_pointer_type(&target_type, &target_type);
  class_destructor = cxx_find_class_destructor(class_record);
  if ( !class_destructor )
  {
    class_destructor = cxx_find_virtual_cast_thunk(class_record, 2);
    if ( !class_destructor )
    {
      object_probe_copy = backend_copy_expression_node(object_expression);
      converted_probe_address = backend_convert_expression_type(object_probe_copy, &target_type);
      stable_probe_address = cxx_copy_stable_object_expression(converted_probe_address);
      if ( !cxx_synthesize_destructor(class_record, stable_probe_address, 2, 0, nullptr) )
        return 0;
      class_destructor = cxx_create_virtual_cast_thunk(&target_type, 2, 0);
    }
  }
  stable_object = cxx_copy_stable_object_expression(object_expression);
  element_address = backend_convert_expression_type(stable_object, &target_type);
  if ( destructor_flags )
    array_bytes = 0;
  else
    array_bytes = backend_type_size_bytes(type_header);
  array_extent_argument = make_typed_constant(array_bytes, sizeof_result_type);
  return cxx_build_vector_new_delete_call(1, class_record, class_destructor, element_address, array_extent_argument, destructor_flags);
}
