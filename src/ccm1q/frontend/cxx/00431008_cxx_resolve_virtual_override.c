/* 00431008 cxx_resolve_virtual_override (READ: IDA. Finds the requested method across base paths and identifies ambiguous overrides.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_matching_member_function(SdsNominalRecordCandidate *lookup_class, SdsTypeHeaderCandidate *requested_type) __asm__("FUN_00430aa8");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type, int comparison_flags, int reserved) __asm__("FUN_004304c4");
extern char __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_vlookup[] __asm__("s_vlookup_004a5a54");
extern int __cdecl cxx_class_base_relationship(int target_class, SdsNominalRecordCandidate *base_scan) __asm__("FUN_0042fa85");
extern int cxx_conflicting_base_path __asm__("DAT_004bdc30");
int __cdecl cxx_resolve_virtual_override(SdsNominalRecordCandidate *lookup_class, SdsNominalRecordCandidate **matching_method, SdsNominalRecordCandidate **matching_base, SdsTypeHeaderCandidate *requested_type, SdsNominalRecordCandidate **visited_bases, int visited_count) __asm__("FUN_00431008");

int __cdecl cxx_resolve_virtual_override(
        SdsNominalRecordCandidate *lookup_class,
        SdsNominalRecordCandidate **matching_method,
        SdsNominalRecordCandidate **matching_base,
        SdsTypeHeaderCandidate *requested_type,
        SdsNominalRecordCandidate **visited_bases,
        int visited_count)
{
  SdsNominalRecordCandidate *visited_type;
  SdsNominalRecordCandidate *base_type;
  bool prefer_virtual_match;
  int selected_match_kind = 0;
  int ambiguous;
  SdsNominalRecordCandidate *base_scan;
  int i;
  int match_kind;
  SdsNominalRecordCandidate *target_class;
  int selected_ambiguous_path;
  SdsNominalRecordCandidate *previous_base;
  SdsNominalRecordCandidate *previous_method;
  SdsNominalRecordCandidate *selected_origin;
  SdsNominalRecordCandidate *current_origin;
  SdsNominalRecordCandidate *selected_method;
  SdsNominalRecordCandidate *method_in_base = nullptr;
  SdsNominalRecordCandidate *record;
  SdsNominalRecordCandidate *selected_base;
  SdsNominalRecordCandidate *origin_in_base;

  *matching_method = nullptr;
  *matching_base = nullptr;
  record = cxx_find_matching_member_function(lookup_class, requested_type);
  if ( !record || cxx_compare_function_types(&record->type_header_18, requested_type, 8, 1) )
  {
    selected_base = nullptr;
    selected_method = nullptr;
    ambiguous = 0;
    selected_ambiguous_path = 0;
    record = lookup_class;
    while ( 1 )
    {
      record = next_base_class_record(record);
      if ( !record )
        break;
      if ( visited_count && *visited_bases == record )
      {
        for ( i = 0; i < visited_count; ++i )
        {
          visited_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&visited_bases[i]->type_header_18);
          record = cxx_find_matching_member_function(visited_type, requested_type);
          if ( record && !cxx_compare_function_types(&record->type_header_18, requested_type, 8, 1) )
          {
            *matching_method = record;
            *matching_base = visited_bases[i];
            return 2;
          }
        }
        ccm_template_error(str_vlookup);
      }
    }
    record = lookup_class;
    while ( 1 )
    {
      record = next_base_class_record(record);
      if ( !record )
        break;
      base_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record->type_header_18);
      match_kind = cxx_resolve_virtual_override(base_type, &method_in_base, &origin_in_base, requested_type, visited_bases, visited_count);
      if ( match_kind >= 0 )
      {
        if ( !origin_in_base )
          origin_in_base = record;
        if ( match_kind == 1 )
        {
          ambiguous = 1;
          if ( !selected_method )
          {
            selected_method = method_in_base;
            selected_base = origin_in_base;
            selected_ambiguous_path = 1;
          }
          break;
        }
        if ( selected_method && (selected_match_kind || match_kind != 2) )
        {
          prefer_virtual_match = selected_match_kind == 2 && !match_kind;
          current_origin = origin_in_base;
          selected_origin = selected_base;
          target_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&origin_in_base->type_header_18);
          base_scan = (SdsNominalRecordCandidate *)ccm_function_descriptor(&selected_origin->type_header_18);
          if ( base_scan == target_class )
          {
            if ( ((current_origin->flags_08 & 0x2000000) == 0 || (selected_origin->flags_08 & 0x2000000) == 0) && !prefer_virtual_match )
            {
              ambiguous = 1;
              break;
            }
          }
          else if ( (current_origin->flags_08 & 0x2000000) != 0 || (selected_origin->flags_08 & 0x2000000) != 0 )
          {
            if ( (current_origin->flags_08 & 0x2000000) == 0 || !cxx_class_base_relationship((int)target_class, base_scan) )
            {
              if ( (selected_origin->flags_08 & 0x2000000) != 0 && cxx_class_base_relationship((int)base_scan, target_class) )
              {
                previous_base = selected_base;
                selected_base = origin_in_base;
                origin_in_base = previous_base;
                previous_method = selected_method;
                selected_method = method_in_base;
                method_in_base = previous_method;
              }
              else if ( !prefer_virtual_match )
              {
                ambiguous = 1;
                break;
              }
            }
          }
          else if ( !prefer_virtual_match )
          {
            ambiguous = 1;
            break;
          }
        }
        else
        {
          selected_method = method_in_base;
          selected_base = origin_in_base;
          selected_match_kind = match_kind;
        }
      }
    }
    if ( selected_method )
    {
      *matching_method = selected_method;
      *matching_base = selected_base;
      if ( ambiguous && !selected_ambiguous_path && method_in_base )
        cxx_conflicting_base_path = (int)origin_in_base;
      if ( !ambiguous && selected_match_kind == 2 )
        return 2;
      return ambiguous;
    }
    else
    {
      return -1;
    }
  }
  else
  {
    *matching_method = record;
    return 0;
  }
}
