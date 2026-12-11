/* 004156a5 pointer_targets_compatible (READ: IDA. Finds a unique base of the source aggregate and checks access to that base.) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int, SdsNominalRecordCandidate *, int *, int *) __asm__("FUN_0042f8bb");
extern int __cdecl cxx_base_is_inaccessible(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, int) __asm__("FUN_004019c5");
int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *derived_type, SdsTypeHeaderCandidate *base_type) __asm__("FUN_004156a5");

int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *derived_type, SdsTypeHeaderCandidate *base_type)
{
  SdsNominalRecordCandidate *derived_class = (SdsNominalRecordCandidate *)struct_descriptor(derived_type);
  SdsTypeDescriptorCandidate *requested_base = struct_descriptor(base_type);
  int ambiguous;
  int access;
  SdsNominalRecordCandidate *base_entry = cxx_resolve_accessible_base_path((int)requested_base, derived_class, &ambiguous, &access);
  return base_entry && !ambiguous && (!access || !cxx_base_is_inaccessible(derived_class, base_entry, 0));
}
