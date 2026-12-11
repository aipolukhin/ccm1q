/* 0047b7fc find_member_record (READ: the member record (class 98) of a descriptor named like the current identifier) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern char identifier_text __asm__("DAT_004be4e0");
extern unsigned __int16 symbol_length_limit __asm__("DAT_004a2764");
SdsNominalRecordCandidate *__cdecl find_member_record(SdsNominalRecordCandidate *cursor) __asm__("FUN_0047b7fc");

SdsNominalRecordCandidate *__cdecl find_member_record(SdsNominalRecordCandidate *cursor)
{
  SdsNominalRecordCandidate *member_record; // [esp+10h] [ebp-4h]

  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member_record = cursor;
    if ( cursor->record_class_14 != 98 )
      break;
  }
  while ( lib_strncmp(cursor->name_prefix_30, &identifier_text, symbol_length_limit) );
  if ( cursor && member_record->record_class_14 == 98 )
    return cursor;
  else
    return nullptr;
}
