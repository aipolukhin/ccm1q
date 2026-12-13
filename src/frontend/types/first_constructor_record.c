#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);

SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor)
{
  SdsSymbol *member;
  SdsSymbol *cursor;

  if ( (descriptor->flags & 0x400) == 0 )
    return 0;
  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( header_is_function(&cursor->type_header) && (member->member_function_flags & 4) != 0 )
      return cursor;
  }
  return 0;
}
