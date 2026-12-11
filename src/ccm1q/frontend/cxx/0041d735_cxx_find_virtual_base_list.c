/* 0041d735 cxx_find_virtual_base_list (READ: IDA. Finds the :vbst marker within the initial class-member sequence.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");

SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record)
{
  SdsNominalRecordCandidate *member;

  member = class_record;
  while ( 1 )
  {
    next_member_record(&member, &member);
    if ( !member || member->record_class_14 != 'b' )
      break;
    if ( !lib_strcmp(str_vbst, member->name_prefix_30) )
      return member;
  }
  return nullptr;
}
