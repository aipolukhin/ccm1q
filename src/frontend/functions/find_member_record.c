#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern char identifier_text;
extern unsigned short symbol_length_limit;
SdsSymbol *__cdecl find_member_record(SdsSymbol *cursor);

SdsSymbol *__cdecl find_member_record(SdsSymbol *cursor)
{
  SdsSymbol *member_record;

  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member_record = cursor;
    if ( cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
  }
  while ( lib_strncmp(cursor->name, &identifier_text, symbol_length_limit) );
  if ( cursor && member_record->record_class == SDS_SYMBOL_MEMBER )
    return cursor;
  else
    return 0;
}
