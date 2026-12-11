/* 0042f8bb cxx_resolve_accessible_base_path (READ: IDA. Walks base paths, propagates access restrictions and detects ambiguity between distinct base subobjects.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int cxx_conflicting_base_path __asm__("DAT_004bdc30");
SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous_out, int *access_out) __asm__("FUN_0042f8bb");

SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous_out, int *access_out)
{
  SdsNominalRecordCandidate *chosen_base;
  int chosen_access;
  int inherited_ambiguity;
  SdsNominalRecordCandidate *candidate_base;
  int candidate_access;
  unsigned int base_type;
  SdsNominalRecordCandidate *record;

  *access_out = 0;
  *ambiguous_out = *access_out;
  inherited_ambiguity = 0;
  chosen_base = nullptr;
  record = derived_class;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    base_type = ccm_function_descriptor(&record->type_header_18);
    if ( requested_base == base_type )
    {
      candidate_base = record;
      candidate_access = 0;
    }
    else
    {
      candidate_base = (SdsNominalRecordCandidate *)cxx_resolve_accessible_base_path(requested_base, base_type, ambiguous_out, &candidate_access);
    }
    if ( candidate_base )
    {
      if ( candidate_access != -1 && (record->flags_08 & 0x1800) != 0 )
      {
        if ( (record->flags_08 & 0x800) != 0 )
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
        if ( (chosen_base->flags_08 & 0x2000000) == 0 || (candidate_base->flags_08 & 0x2000000) == 0 )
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
    return nullptr;
  if ( *ambiguous_out && !inherited_ambiguity )
  {
    if ( candidate_base )
      cxx_conflicting_base_path = (int)candidate_base;
  }
  *access_out = chosen_access;
  return chosen_base;
}
