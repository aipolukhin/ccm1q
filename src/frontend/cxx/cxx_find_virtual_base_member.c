/* Finds a base-class member record for the given virtual base type. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbas[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
SdsSymbol *__cdecl cxx_find_virtual_base_member(SdsSymbol *descriptor, SdsSymbol *base_type);

SdsSymbol *__cdecl cxx_find_virtual_base_member(SdsSymbol *descriptor, SdsSymbol *base_type)
{
  SdsSymbol *cursor;

  cursor = cxx_find_virtual_base_list(descriptor);
  if ( !cursor )
    return 0;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( !lib_strcmp(cursor->name, str_vbas) && (SdsSymbol *)ccm_function_descriptor(&cursor->type_header) == base_type )
      return cursor;
  }
  return 0;
}
