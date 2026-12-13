/* Finds the :vbst marker within the initial class-member sequence. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbst[];
SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);

SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record)
{
  SdsSymbol *member;

  member = class_record;
  while ( 1 )
  {
    next_member_record(&member, &member);
    if ( !member || member->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( !lib_strcmp(str_vbst, member->name) )
      return member;
  }
  return 0;
}
