/* Finds the requested method across base paths and identifies ambiguous overrides. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl cxx_find_matching_member_function(SdsSymbol *lookup_class, SdsTypeHeader *requested_type);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *first_type, SdsTypeHeader *second_type, int comparison_flags, int reserved);
extern char __cdecl ccm_template_error(char *Source);
extern char str_vlookup[];
extern int __cdecl cxx_class_base_relationship(int target_class, SdsSymbol *base_scan);
extern int cxx_conflicting_base_path;
int __cdecl cxx_resolve_virtual_override(SdsSymbol *lookup_class, SdsSymbol **matching_method, SdsSymbol **matching_base, SdsTypeHeader *requested_type, SdsSymbol **visited_bases, int visited_count);

int __cdecl cxx_resolve_virtual_override(
        SdsSymbol *lookup_class,
        SdsSymbol **matching_method,
        SdsSymbol **matching_base,
        SdsTypeHeader *requested_type,
        SdsSymbol **visited_bases,
        int visited_count)
{
  SdsSymbol *visited_type;
  SdsSymbol *base_type;
  bool prefer_virtual_match;
  int selected_match_kind = 0;
  int ambiguous;
  SdsSymbol *base_scan;
  int i;
  int match_kind;
  SdsSymbol *target_class;
  int selected_ambiguous_path;
  SdsSymbol *previous_base;
  SdsSymbol *previous_method;
  SdsSymbol *selected_origin;
  SdsSymbol *current_origin;
  SdsSymbol *selected_method;
  SdsSymbol *method_in_base = 0;
  SdsSymbol *record;
  SdsSymbol *selected_base;
  SdsSymbol *origin_in_base;

  *matching_method = 0;
  *matching_base = 0;
  record = cxx_find_matching_member_function(lookup_class, requested_type);
  if ( !record || cxx_compare_function_types(&record->type_header, requested_type, 8, 1) )
  {
    selected_base = 0;
    selected_method = 0;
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
          visited_type = (SdsSymbol *)ccm_function_descriptor(&visited_bases[i]->type_header);
          record = cxx_find_matching_member_function(visited_type, requested_type);
          if ( record && !cxx_compare_function_types(&record->type_header, requested_type, 8, 1) )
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
      base_type = (SdsSymbol *)ccm_function_descriptor(&record->type_header);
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
          target_class = (SdsSymbol *)ccm_function_descriptor(&origin_in_base->type_header);
          base_scan = (SdsSymbol *)ccm_function_descriptor(&selected_origin->type_header);
          if ( base_scan == target_class )
          {
            if ( ((current_origin->flags & 0x2000000) == 0 || (selected_origin->flags & 0x2000000) == 0) && !prefer_virtual_match )
            {
              ambiguous = 1;
              break;
            }
          }
          else if ( (current_origin->flags & 0x2000000) != 0 || (selected_origin->flags & 0x2000000) != 0 )
          {
            if ( (current_origin->flags & 0x2000000) == 0 || !cxx_class_base_relationship((int)target_class, base_scan) )
            {
              if ( (selected_origin->flags & 0x2000000) != 0 && cxx_class_base_relationship((int)base_scan, target_class) )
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
