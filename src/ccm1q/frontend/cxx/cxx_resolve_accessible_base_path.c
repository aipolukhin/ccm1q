/* Walks base paths, propagates access restrictions and detects ambiguity between distinct base subobjects. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int cxx_conflicting_base_path;
SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous_out, int *access_out);

SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous_out, int *access_out)
{
  SdsSymbol *chosen_base;
  int chosen_access;
  int inherited_ambiguity;
  SdsSymbol *candidate_base;
  int candidate_access;
  unsigned int base_type;
  SdsSymbol *record;

  *access_out = 0;
  *ambiguous_out = *access_out;
  inherited_ambiguity = 0;
  chosen_base = 0;
  record = derived_class;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    base_type = ccm_function_descriptor(&record->type_header);
    if ( requested_base == base_type )
    {
      candidate_base = record;
      candidate_access = 0;
    }
    else
    {
      candidate_base = (SdsSymbol *)cxx_resolve_accessible_base_path(requested_base, base_type, ambiguous_out, &candidate_access);
    }
    if ( candidate_base )
    {
      if ( candidate_access != -1 && (record->flags & 0x1800) != 0 )
      {
        if ( (record->flags & 0x800) != 0 )
          candidate_access = -1;
        else
          candidate_access = 1;
      }
      if ( *ambiguous_out )
      {
        if ( !chosen_base )
        {
          chosen_base = candidate_base;
          inherited_ambiguity = 1;
        }
        break;
      }
      if ( chosen_base )
      {
        if ( (chosen_base->flags & 0x2000000) == 0 || (candidate_base->flags & 0x2000000) == 0 )
        {
          *ambiguous_out = 1;
          break;
        }
        if ( chosen_access && candidate_access != -1 )
          chosen_access = candidate_access;
      }
      else
      {
        chosen_base = candidate_base;
        chosen_access = candidate_access;
      }
    }
  }
  if ( !chosen_base )
    return 0;
  if ( *ambiguous_out && !inherited_ambiguity )
  {
    if ( candidate_base )
      cxx_conflicting_base_path = (int)candidate_base;
  }
  *access_out = chosen_access;
  return chosen_base;
}
