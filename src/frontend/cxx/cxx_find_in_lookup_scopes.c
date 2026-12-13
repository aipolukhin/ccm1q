/* Searches class scopes from innermost outward and falls back to identifier lookup. Updates the active depth for the result. */
#include "compiler_abi.h"
extern int __cdecl cxx_find_member_in_class(SdsSymbol *, SdsSymbol **, SdsTypeHeader **, int *, char);
extern int __cdecl ccm_find_internal_symbol(char);
SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode);

SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode)
{
  int lookup_status;
  int scope_index;
  SdsSymbol *matching_member;
  short *scope_count = lookup_state;
  SdsSymbol **scopes = (SdsSymbol **)((char *)lookup_state + 4);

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
  matching_member = (SdsSymbol *)ccm_find_internal_symbol(lookup_mode);
  if ( !matching_member && (lookup_mode & 2) != 0 )
    matching_member = (SdsSymbol *)ccm_find_internal_symbol(lookup_mode | 1);
  if ( matching_member )
    *scope_count = 0;
  return matching_member;
}
