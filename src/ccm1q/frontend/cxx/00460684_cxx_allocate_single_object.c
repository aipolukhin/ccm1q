/* 00460684 cxx_allocate_single_object (READ: IDA. Builds the allocation call for a single class object unless the placement-argument lookup claims it.) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl cxx_probe_class_operator_new(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00461194");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern _DWORD __cdecl cxx_call_operator_new(SdsNodeCandidate *argument_tree, SdsNominalRecordCandidate *class_record) __asm__("FUN_004606e0");
int __cdecl cxx_allocate_single_object(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00460684");

int __cdecl cxx_allocate_single_object(SdsTypeHeaderCandidate *type_header)
{
  unsigned int object_bytes;
  SdsNodeCandidate *size_argument;
  SdsTypeHeaderCandidate *size_type;
  SdsTypeDescriptorCandidate *class_descriptor;

  if ( (int)cxx_probe_class_operator_new(type_header) > 0 )
    return 0;
  class_descriptor = struct_descriptor(type_header);
  size_type = sizeof_result_type;
  object_bytes = backend_type_size_bytes(type_header);
  size_argument = make_typed_constant(object_bytes, size_type);
  return cxx_call_operator_new(size_argument, (SdsNominalRecordCandidate *)class_descriptor);
}
