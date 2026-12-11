/* 0041d9fc cxx_find_copy_assignment (READ: IDA. Searches operator= overloads for the class copy assignment signature.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_operator_004a4078[] __asm__("s_operator=_004a4078");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
extern int __cdecl cxx_matches_copy_signature(SdsNominalRecordCandidate *member, SdsNominalRecordCandidate *descriptor, int requested_formal_count) __asm__("FUN_0041e4db");
SdsNominalRecordCandidate *__cdecl cxx_find_copy_assignment(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d9fc");

SdsNominalRecordCandidate *__cdecl cxx_find_copy_assignment(SdsNominalRecordCandidate *descriptor)
{
  SdsNominalRecordCandidate *cursor;

  cursor = descriptor;
  do
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class_14 != 98 )
      return nullptr;
  }
  while ( lib_strcmp(cursor->name_prefix_30, str_operator_004a4078) );
  lib_strcpy(&identifier_text, str_operator_004a4078);
  while ( !cxx_matches_copy_signature(cursor, descriptor, 1) )
  {
    cursor = cxx_next_same_name_in_scope(cursor, 0);
    if ( !cursor )
      return nullptr;
  }
  return cursor;
}
