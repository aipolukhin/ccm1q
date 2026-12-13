#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);

SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start)
{
  *cursor = *start;
find_next_parameter:
  while ( 2 )
  {
    *cursor = (*cursor)->next;
    if ( !*cursor )
      return cursor;
    switch ( (*cursor)->record_class )
    {
      case SDS_SYMBOL_FRAME_OBJECT:
      case SDS_SYMBOL_REGISTER_OBJECT:
      case SDS_SYMBOL_SPLIT_OBJECT:
      case SDS_SYMBOL_FORMAL_END:
        return cursor;
      case SDS_SYMBOL_FORMAL_LIST:
        break;
      case SDS_SYMBOL_STRUCT_TAG:
      case SDS_SYMBOL_UNION_TAG:
      case SDS_SYMBOL_ENUM_TAG:
        while ( (*next_member_record(cursor, cursor))->record_class == SDS_SYMBOL_MEMBER )
          ;
        continue;
      default:
        continue;
    }
    break;
  }
  while ( 1 )
  {
    next_parameter_record(cursor, cursor);
    if ( !*cursor )
      return cursor;
    if ( (*cursor)->record_class == SDS_SYMBOL_FORMAL_END )
      goto find_next_parameter;
  }
}
