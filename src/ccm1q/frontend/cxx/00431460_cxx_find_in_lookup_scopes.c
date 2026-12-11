/* 00431460 cxx_find_in_lookup_scopes (READ: IDA. Searches class scopes from innermost outward and falls back to identifier lookup. Updates the active depth for the result.) */
#include "ccm1q_raw.h"
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, SdsTypeHeaderCandidate **, int *, char) __asm__("FUN_00430b7a");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode) __asm__("FUN_00431460");

SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode)
{
  int lookup_status;
  int scope_index;
  SdsNominalRecordCandidate *matching_member;
  __int16 *scope_count = lookup_state;
  SdsNominalRecordCandidate **scopes = (SdsNominalRecordCandidate **)((char *)lookup_state + 4);

  scope_index = *scope_count;
  *path_out = 0;
  *access_out = 0;
  *status_out = *access_out;
  while ( scope_index-- )
  {
    lookup_status = cxx_find_member_in_class(scopes[scope_index], &matching_member, path_out, access_out, lookup_mode);
    if ( lookup_status >= 0 )
    {
      *scope_count = scope_index + 1;
      *status_out = lookup_status;
      return matching_member;
    }
  }
  matching_member = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(lookup_mode);
  if ( !matching_member && (lookup_mode & 2) != 0 )
    matching_member = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(lookup_mode | 1);
  if ( matching_member )
    *scope_count = 0;
  return matching_member;
}
