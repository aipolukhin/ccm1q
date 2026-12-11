/* 00401a86 cxx_has_friend_class (READ: IDA. Walks friend-class records and compares their resolved class types by identity.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_next_friend_class_record(SdsNominalRecordCandidate *cursor) __asm__("FUN_004301d8");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
int __cdecl cxx_has_friend_class(SdsTypeDescriptorCandidate *friend_type, SdsNominalRecordCandidate *friend_scan) __asm__("FUN_00401a86");

int __cdecl cxx_has_friend_class(SdsTypeDescriptorCandidate *friend_type, SdsNominalRecordCandidate *friend_scan)
{
  while ( 1 )
  {
    friend_scan = cxx_next_friend_class_record(friend_scan);
    if ( !friend_scan )
      break;
    if ( struct_descriptor(&friend_scan->type_header_18) == friend_type )
      return 1;
  }
  return 0;
}
