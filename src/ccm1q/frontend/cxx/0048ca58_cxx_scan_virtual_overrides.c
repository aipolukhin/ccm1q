/* 0048ca58 cxx_scan_virtual_overrides (READ: IDA. Walks base classes once, recognizes matching virtual methods, and reports virtual and pure-override flags.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, int *) __asm__("FUN_0041d6b2");
extern char cxx_base_override_marks[] __asm__("DAT_004bb8bf");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode) __asm__("FUN_004308cc");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type, int comparison_flags, int reserved) __asm__("FUN_004304c4");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_function_differs_from_virtu[] __asm__("s_function_'%s'_differs_from_virtu_004b51e0");
extern int cxx_base_flags __asm__("DAT_004bcc80");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
extern char __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char str_may_hide_virtual_function __asm__("DAT_004b5218");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
BOOL __cdecl cxx_scan_virtual_overrides(SdsNominalRecordCandidate *base_cursor, SdsTypeHeaderCandidate *requested_type, int *override_flags, SdsNominalRecordCandidate **visited_bases, int *visited_count) __asm__("FUN_0048ca58");

BOOL __cdecl cxx_scan_virtual_overrides(SdsNominalRecordCandidate *base_cursor, SdsTypeHeaderCandidate *requested_type, int *override_flags, SdsNominalRecordCandidate **visited_bases, int *visited_count)
{
  int visited_index;
  int comparison;
  BOOL matched_override;
  SdsNominalRecordCandidate *candidate_method;
  int incompatible_formals;
  SdsNominalRecordCandidate *first_method;
  int compatible_formals;
  SdsNominalRecordCandidate *base_class;

  matched_override = 0;
  while ( 1 )
  {
    base_cursor = next_base_class_record(base_cursor);
    if ( !base_cursor )
      break;
    base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_cursor->type_header_18);
    visited_index = cxx_visit_base_once(base_class, visited_bases, visited_count);
    if ( visited_index )
    {
      if ( (base_cursor->flags_08 & 0x2000000) != 0 && cxx_base_override_marks[visited_index] )
        *override_flags |= 1u;
    }
    else
    {
      cxx_base_override_marks[*visited_count] = 0;
      candidate_method = cxx_find_nested_tag(base_class, 0);
      if ( candidate_method && header_is_function(&candidate_method->type_header_18) )
      {
        incompatible_formals = 0;
        compatible_formals = 0;
        first_method = candidate_method;
        do
        {
          if ( (candidate_method->flags_06 & 1) != 0 )
          {
            comparison = cxx_compare_function_types(requested_type, &candidate_method->type_header_18, 8, 1);
            if ( comparison >= 0 )
              compatible_formals = 1;
            if ( comparison )
            {
              if ( comparison <= 0 )
                incompatible_formals = 1;
              else
                report_error_with_text(str_function_differs_from_virtu, (int)candidate_method->name_prefix_30);
            }
            else
            {
              matched_override = 1;
              cxx_base_override_marks[*visited_count] = 1;
              if ( (*override_flags & 2) == 0 && (candidate_method->flags_06 & 0x40) != 0 )
              {
                if ( cxx_base_flags )
                  --cxx_base_flags;
                *override_flags |= 2u;
              }
              if ( (base_cursor->flags_08 & 0x2000000) != 0 )
                *override_flags |= 1u;
            }
          }
          candidate_method = cxx_next_same_name_in_scope(candidate_method, 0);
        }
        while ( candidate_method );
        if ( incompatible_formals && !compatible_formals )
          report_warning_with_text(&str_may_hide_virtual_function, (int)first_method->name_prefix_30);
      }
    }
    if ( !matched_override )
      matched_override = cxx_scan_virtual_overrides(base_class, requested_type, override_flags, visited_bases, visited_count) != 0;
  }
  return matched_override;
}
