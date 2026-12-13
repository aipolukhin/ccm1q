/* Reports whether any table must be emitted and whether the primary class needs its own table. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern int __cdecl cxx_base_has_virtual_table_mark(SdsSymbol *);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbst[];
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern unsigned int __cdecl cxx_has_virtual_base(SdsSymbol *record);
int __cdecl cxx_needs_virtual_tables(SdsSymbol *record, int *needs_primary_table);

int __cdecl cxx_needs_virtual_tables(SdsSymbol *record, int *needs_primary_table)
{
  int base_table_offset;
  SdsSymbol *primary_base_type;
  SdsSymbol *cursor;

  *needs_primary_table = 0;
  cursor = record;
  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    if ( cursor->record_class != SDS_SYMBOL_MEMBER )
      break;
  }
  while ( !header_is_function(&cursor->type_header) || (cursor->member_function_flags & 1) == 0 );
  if ( cursor && cursor->record_class == SDS_SYMBOL_MEMBER )
  {
    *needs_primary_table = 1;
    return 1;
  }
  else if ( cxx_has_virtual_base(record) )
  {
    cursor = next_base_class_record(record);
    if ( (cursor->flags & 0x2000000) != 0 )
      return cxx_base_has_virtual_table_mark(record);
    primary_base_type = (SdsSymbol *)ccm_function_descriptor(&cursor->type_header);
    base_table_offset = primary_base_type->payload;
    cursor = next_base_class_record(primary_base_type);
    if ( cursor )
    {
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
          break;
        if ( !lib_strcmp(str_vbst, cursor->name) )
        {
          base_table_offset = cursor->payload;
          break;
        }
      }
    }
    cursor = cxx_find_virtual_base_list(record);
    if ( cursor->payload != base_table_offset )
      return cxx_base_has_virtual_table_mark(record);
    else
      return 0;
  }
  else
  {
    return 0;
  }
}
