/* Walks base classes once, recognizes matching virtual methods, and reports virtual and pure-override flags. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_visit_base_once(SdsSymbol *, SdsSymbol **, int *);
extern char cxx_base_override_marks[];
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *first_type, SdsTypeHeader *second_type, int comparison_flags, int reserved);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_function_differs_from_virtu[];
extern int cxx_base_flags;
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
extern char __cdecl report_warning_with_text(char *Format, int);
extern char str_may_hide_virtual_function;
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
int __cdecl cxx_scan_virtual_overrides(SdsSymbol *base_cursor, SdsTypeHeader *requested_type, int *override_flags, SdsSymbol **visited_bases, int *visited_count);

int __cdecl cxx_scan_virtual_overrides(SdsSymbol *base_cursor, SdsTypeHeader *requested_type, int *override_flags, SdsSymbol **visited_bases, int *visited_count)
{
  int visited_index;
  int comparison;
  int matched_override;
  SdsSymbol *candidate_method;
  int incompatible_formals;
  SdsSymbol *first_method;
  int compatible_formals;
  SdsSymbol *base_class;

  matched_override = 0;
  while ( 1 )
  {
    base_cursor = next_base_class_record(base_cursor);
    if ( !base_cursor )
      break;
    base_class = (SdsSymbol *)ccm_function_descriptor(&base_cursor->type_header);
    visited_index = cxx_visit_base_once(base_class, visited_bases, visited_count);
    if ( visited_index )
    {
      if ( (base_cursor->flags & 0x2000000) != 0 && cxx_base_override_marks[visited_index] )
        *override_flags |= 1u;
    }
    else
    {
      cxx_base_override_marks[*visited_count] = 0;
      candidate_method = cxx_find_nested_tag(base_class, 0);
      if ( candidate_method && header_is_function(&candidate_method->type_header) )
      {
        incompatible_formals = 0;
        compatible_formals = 0;
        first_method = candidate_method;
        do
        {
          if ( (candidate_method->member_function_flags & 1) != 0 )
          {
            comparison = cxx_compare_function_types(requested_type, &candidate_method->type_header, 8, 1);
            if ( comparison >= 0 )
              compatible_formals = 1;
            if ( comparison )
            {
              if ( comparison <= 0 )
                incompatible_formals = 1;
              else
                report_error_with_text(str_function_differs_from_virtu, (int)candidate_method->name);
            }
            else
            {
              matched_override = 1;
              cxx_base_override_marks[*visited_count] = 1;
              if ( (*override_flags & 2) == 0 && (candidate_method->member_function_flags & 0x40) != 0 )
              {
                if ( cxx_base_flags )
                  --cxx_base_flags;
                *override_flags |= 2u;
              }
              if ( (base_cursor->flags & 0x2000000) != 0 )
                *override_flags |= 1u;
            }
          }
          candidate_method = cxx_next_same_name_in_scope(candidate_method, 0);
        }
        while ( candidate_method );
        if ( incompatible_formals && !compatible_formals )
          report_warning_with_text(&str_may_hide_virtual_function, (int)first_method->name);
      }
    }
    if ( !matched_override )
      matched_override = cxx_scan_virtual_overrides(base_class, requested_type, override_flags, visited_bases, visited_count) != 0;
  }
  return matched_override;
}
