/* Scans nominal records for class i, advancing across nested declaration and formal-parameter groups. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
SdsSymbol *__cdecl cxx_next_friend_class_record(SdsSymbol *record_scan);

SdsSymbol *__cdecl cxx_next_friend_class_record(SdsSymbol *record_scan)
{
next_record:
  while ( 2 )
  {
    record_scan = record_scan->next;
    if ( !record_scan )
      return 0;
    switch ( record_scan->record_class )
    {
      case 'i':
        return record_scan;
      case SDS_SYMBOL_FORMAL_LIST:
        while ( (*next_parameter_record(&record_scan, &record_scan))->record_class != SDS_SYMBOL_FORMAL_END )
          ;
        continue;
      case SDS_SYMBOL_STRUCT_TAG:
      case SDS_SYMBOL_UNION_TAG:
      case SDS_SYMBOL_ENUM_TAG:
        if ( (record_scan->flags & 0x4000) != 0 )
          continue;
        break;
      case SDS_SYMBOL_STRUCT_END:
      case SDS_SYMBOL_UNION_END:
        return 0;
      default:
        continue;
    }
    break;
  }
  while ( 1 )
  {
    next_member_record(&record_scan, &record_scan);
    if ( !record_scan )
      return 0;
    if ( record_scan->record_class != SDS_SYMBOL_MEMBER )
      goto next_record;
  }
}
