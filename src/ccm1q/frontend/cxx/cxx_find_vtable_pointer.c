/* Locates the compiler-created virtual table pointer member in a class. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vptr[];
SdsSymbol *__cdecl cxx_find_vtable_pointer(SdsSymbol *descriptor);

SdsSymbol *__cdecl cxx_find_vtable_pointer(SdsSymbol *descriptor)
{
  SdsSymbol *cursor;

  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( !lib_strcmp(str_vptr, cursor->name) )
      return cursor;
  }
  return 0;
}
