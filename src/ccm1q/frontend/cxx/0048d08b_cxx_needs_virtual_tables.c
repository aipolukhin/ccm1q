/* 0048d08b cxx_needs_virtual_tables (READ: IDA. Reports whether any table must be emitted and whether the primary class needs its own table.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern int __cdecl cxx_base_has_virtual_table_mark(SdsNominalRecordCandidate *) __asm__("FUN_0048d2a1");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern _DWORD __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *record) __asm__("FUN_0042fd14");
int __cdecl cxx_needs_virtual_tables(SdsNominalRecordCandidate *record, int *needs_primary_table) __asm__("FUN_0048d08b");

int __cdecl cxx_needs_virtual_tables(SdsNominalRecordCandidate *record, int *needs_primary_table)
{
  int base_table_offset;
  SdsNominalRecordCandidate *primary_base_type;
  SdsNominalRecordCandidate *cursor;

  *needs_primary_table = 0;
  cursor = record;
  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    if ( cursor->record_class_14 != 'b' )
      break;
  }
  while ( !header_is_function(&cursor->type_header_18) || (cursor->flags_06 & 1) == 0 );
  if ( cursor && cursor->record_class_14 == 'b' )
  {
    *needs_primary_table = 1;
    return 1;
  }
  else if ( cxx_has_virtual_base(record) )
  {
    cursor = next_base_class_record(record);
    if ( (cursor->flags_08 & 0x2000000) != 0 )
      return cxx_base_has_virtual_table_mark(record);
    primary_base_type = (SdsNominalRecordCandidate *)ccm_function_descriptor(&cursor->type_header_18);
    base_table_offset = *(_DWORD *)&primary_base_type->flags_04;
    cursor = next_base_class_record(primary_base_type);
    if ( cursor )
    {
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor || cursor->record_class_14 != 'b' )
          break;
        if ( !lib_strcmp(str_vbst, cursor->name_prefix_30) )
        {
          base_table_offset = *(_DWORD *)&cursor->flags_04;
          break;
        }
      }
    }
    cursor = cxx_find_virtual_base_list(record);
    if ( *(_DWORD *)&cursor->flags_04 != base_table_offset )
      return cxx_base_has_virtual_table_mark(record);
    else
      return 0;
  }
  else
  {
    return 0;
  }
}
