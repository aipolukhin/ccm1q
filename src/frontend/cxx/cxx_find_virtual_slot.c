/* Finds the virtual slot of the matching function name and signature in one class. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *first_type, SdsTypeHeader *second_type, int comparison_flags, int reserved);
int __cdecl cxx_find_virtual_slot(SdsSymbol *class_record, char *member_name, SdsTypeHeader *requested_type);

int __cdecl cxx_find_virtual_slot(SdsSymbol *class_record, char *member_name, SdsTypeHeader *requested_type)
{
  SdsSymbol *member;

  member = class_record;
  while ( 1 )
  {
    next_member_record(&member, &member);
    if ( !member || member->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( header_is_function(&member->type_header)
      && (member->member_function_flags & 1) != 0
      && !lib_strcmp(member->name, member_name)
      && !cxx_compare_function_types(requested_type, &member->type_header, 8, 1) )
    {
      return member->vtable_slot;
    }
  }
  return -1;
}
