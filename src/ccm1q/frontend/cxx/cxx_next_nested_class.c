/* Enumerates complete nested class and union declarations, skipping member and parameter sequences. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
SdsSymbol *__cdecl cxx_next_nested_class(SdsSymbol *parent_class, SdsSymbol *nested_cursor);

SdsSymbol *__cdecl cxx_next_nested_class(SdsSymbol *parent_class, SdsSymbol *nested_cursor)
{
  if ( nested_cursor )
  {
    do
      next_member_record(&nested_cursor, &nested_cursor);
    while ( nested_cursor && nested_cursor->record_class == SDS_SYMBOL_MEMBER );
  }
  else
    nested_cursor = parent_class;

  if ( !nested_cursor )
    return 0;
  while ( (nested_cursor = nested_cursor->next) )
  {
    switch ( nested_cursor->record_class )
    {
      case SDS_SYMBOL_FORMAL_LIST:
        while ( (*next_parameter_record(&nested_cursor, &nested_cursor))->record_class != SDS_SYMBOL_FORMAL_END )
          ;
        break;
      case SDS_SYMBOL_STRUCT_TAG:
      case SDS_SYMBOL_UNION_TAG:
        if ( !(nested_cursor->flags & 0x4000)
            && (nested_cursor->payload || !nested_cursor->type_header.kind_qualifiers) )
          return nested_cursor;
        break;
      case SDS_SYMBOL_STRUCT_END:
      case SDS_SYMBOL_UNION_END:
        return 0;
    }
  }
  return 0;
}
