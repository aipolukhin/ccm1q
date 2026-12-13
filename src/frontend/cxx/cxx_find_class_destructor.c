#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record);

SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record)
{
  SdsSymbol *member_scan;

  if ( (class_record->flags & 0x400) == 0 )
    return 0;
  member_scan = class_record;
  while ( 1 )
  {
    next_member_record(&member_scan, &member_scan);
    if ( !member_scan || member_scan->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( header_is_function(&member_scan->type_header) && (member_scan->member_function_flags & 8) != 0 )
      return member_scan;
  }
  return 0;
}
