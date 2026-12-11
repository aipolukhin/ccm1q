/* 0048cd98 cxx_count_inherited_pure_virtuals (READ: IDA. Counts inherited pure virtual members minus overrides while counting each virtual base only once.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl cxx_visit_base_once(SdsNominalRecordCandidate *base, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0041d6b2");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_pvcnt[] __asm__("s_pvcnt_004b524c");
int __cdecl cxx_count_inherited_pure_virtuals(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0048cd98");

int __cdecl cxx_count_inherited_pure_virtuals(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **visited, int *count)
{
  int pure_virtual_count;
  SdsNominalRecordCandidate *cursor;
  SdsNominalRecordCandidate *member_view;
  SdsNominalRecordCandidate *base;
  SdsNominalRecordCandidate *record;

  pure_virtual_count = 0;
  record = class_record;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    base = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record->type_header_18);
    if ( (record->flags_08 & 0x2000000) == 0 || !cxx_visit_base_once(base, visited, count) )
    {
      cursor = base;
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor )
          break;
        member_view = cursor;
        if ( cursor->record_class_14 != 'b' )
          break;
        if ( header_is_function(&member_view->type_header_18) )
        {
          if ( (member_view->flags_06 & 0x40) != 0 )
            ++pure_virtual_count;
          if ( (member_view->flags_06 & 0x80u) != 0 )
            --pure_virtual_count;
        }
      }
      pure_virtual_count += cxx_count_inherited_pure_virtuals(base, visited, count);
    }
  }
  if ( pure_virtual_count < 0 )
    ccm_template_error(str_pvcnt);
  return pure_virtual_count;
}
