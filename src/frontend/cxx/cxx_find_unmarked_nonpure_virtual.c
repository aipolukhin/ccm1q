/* Finds the first virtual member that lacks both the pure flag and symbol flag 0x4000. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
SdsSymbol *__cdecl cxx_find_unmarked_nonpure_virtual(SdsSymbol *class_record);

SdsSymbol *__cdecl cxx_find_unmarked_nonpure_virtual(SdsSymbol *class_record)
{
  SdsSymbol *cursor;

  if ( (class_record->flags & 0x10) == 0 )
    return 0;
  cursor = class_record;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    if ( cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( header_is_function(&cursor->type_header)
      && (cursor->payload & 0x410000) == 0x10000
      && (cursor->flags & 0x4000) == 0 )
    {
      return cursor;
    }
  }
  return 0;
}
