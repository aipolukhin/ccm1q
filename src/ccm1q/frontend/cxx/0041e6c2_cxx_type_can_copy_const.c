/* 0041e6c2 cxx_type_can_copy_const (READ: IDA. Tests whether assignment or construction of a class type accepts a const source.) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_assignment(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d9fc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_constructor(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041daf6");
extern SdsNominalRecordCandidate *__cdecl cxx_find_const_copy_overload(SdsNominalRecordCandidate *member, SdsNominalRecordCandidate *descriptor, int a3) __asm__("FUN_0041e5cf");
BOOL __cdecl cxx_type_can_copy_const(SdsTypeHeaderCandidate *type_header, int assignment_operation) __asm__("FUN_0041e6c2");

BOOL __cdecl cxx_type_can_copy_const(SdsTypeHeaderCandidate *type_header, int assignment_operation)
{
  SdsNominalRecordCandidate *copy_method;
  SdsNominalRecordCandidate *descriptor;

  descriptor = (SdsNominalRecordCandidate *)struct_descriptor(type_header);
  if ( assignment_operation )
    copy_method = cxx_find_copy_assignment(descriptor);
  else
    copy_method = cxx_find_copy_constructor(descriptor);
  return !copy_method || cxx_find_const_copy_overload(copy_method, descriptor, assignment_operation);
}
