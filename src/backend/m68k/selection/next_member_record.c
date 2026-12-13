#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);

SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start)
{
  *cursor = *start;
find_next_member:
  while ( 2 )
  {
    *cursor = (*cursor)->next;
    if ( !*cursor )
      return cursor;
    switch ( (*cursor)->record_class )
    {
      case SDS_SYMBOL_MEMBER:
      case SDS_SYMBOL_STRUCT_END:
      case SDS_SYMBOL_UNION_END:
      case SDS_SYMBOL_ENUM_END:
        return cursor;
      case SDS_SYMBOL_FORMAL_LIST:
        while ( 1 )
        {
          next_parameter_record(cursor, cursor);
          if ( !*cursor )
            return cursor;
          if ( (*cursor)->record_class == SDS_SYMBOL_FORMAL_END )
            goto find_next_member;
        }
      case SDS_SYMBOL_STRUCT_TAG:
      case SDS_SYMBOL_UNION_TAG:
      case SDS_SYMBOL_ENUM_TAG:
        if ( compiler_options.dialect && ((*cursor)->flags & 0x4000) != 0 )
          continue;
        break;
      default:
        continue;
    }
    break;
  }
  while ( 1 )
  {
    next_member_record(cursor, cursor);
    if ( !*cursor )
      return cursor;
    if ( (*cursor)->record_class != SDS_SYMBOL_MEMBER )
      goto find_next_member;
  }
}
