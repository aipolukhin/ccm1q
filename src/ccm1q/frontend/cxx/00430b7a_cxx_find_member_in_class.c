/* 00430b7a cxx_find_member_in_class (READ: IDA. Starts member lookup with an empty base path and a full 32-bit sink for the virtual owner.) */
#include "ccm1q_raw.h"
struct CxxLookupPath;
extern int __cdecl cxx_find_member_in_base_graph(SdsNominalRecordCandidate *, int, SdsNominalRecordCandidate **,
                                         SdsTypeHeaderCandidate **, int *, char, const struct CxxLookupPath *, _DWORD *) __asm__("FUN_00430bb1");
int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");

int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode)
{
  _DWORD virtual_owner;

  return cxx_find_member_in_base_graph(class_record, 0, member_out, path_out, access_out, lookup_mode, 0, &virtual_owner);
}
