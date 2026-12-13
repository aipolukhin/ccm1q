/* Counts inherited pure virtual members minus overrides while counting each virtual base only once. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_pvcnt[];
int __cdecl cxx_count_inherited_pure_virtuals(SdsSymbol *class_record, SdsSymbol **visited, int *count);

int __cdecl cxx_count_inherited_pure_virtuals(SdsSymbol *class_record, SdsSymbol **visited, int *count)
{
  int pure_virtual_count;
  SdsSymbol *cursor;
  SdsSymbol *member_view;
  SdsSymbol *base;
  SdsSymbol *record;

  pure_virtual_count = 0;
  record = class_record;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    base = (SdsSymbol *)ccm_function_descriptor(&record->type_header);
    if ( (record->flags & 0x2000000) == 0 || !cxx_visit_base_once(base, visited, count) )
    {
      cursor = base;
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor )
          break;
        member_view = cursor;
        if ( cursor->record_class != SDS_SYMBOL_MEMBER )
          break;
        if ( header_is_function(&member_view->type_header) )
        {
          if ( (member_view->member_function_flags & 0x40) != 0 )
            ++pure_virtual_count;
          if ( (member_view->member_function_flags & 0x80u) != 0 )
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
