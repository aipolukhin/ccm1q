/* 0048c740 cxx_find_vtable_pointer (READ: IDA. Locates the compiler-created virtual table pointer member in a class.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vptr[] __asm__("s_:vptr_004a3f88");
SdsNominalRecordCandidate *__cdecl cxx_find_vtable_pointer(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0048c740");

SdsNominalRecordCandidate *__cdecl cxx_find_vtable_pointer(SdsNominalRecordCandidate *descriptor)
{
  SdsNominalRecordCandidate *cursor;

  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor || cursor->record_class_14 != 'b' )
      break;
    if ( !lib_strcmp(str_vptr, cursor->name_prefix_30) )
      return cursor;
  }
  return nullptr;
}
